/* The Python loops of airloop.py, engineloop.py and driveloop.py once more in C, for speed: 10 ms per call, firmware tasks included.
 *
 * The Python code is the model, this is its copy: the same operations on the same doubles in the same order, so that every bit of the result is the
 * same (test_speed.py). No number of the model is here, native.py hands them over. A change in the Python code makes native.py fall back to it until
 * this file is changed, too. Function names are those of the Python methods, `kind` tells whose method it is.
 */
#include <math.h>
#include <string.h>
#include "machine.h"

enum { AIR, ENGINE, CUT, DRIVE, GEAR };
enum { FAILED = 1, HOOK = 2 };
#define AXIS 64
#define LATE 1024
#define DEAD 256
#define SEGMENTS 16

typedef struct { s32 nx, ny; double x[AXIS], y[AXIS], z[AXIS][AXIS]; } Table;
typedef struct { s32 n; double x[AXIS], y[AXIS]; } Curve;

/* same order as native.py */
typedef struct {
    /* in and out */
    double rpm, plate, map, p, phase, true_charge, flow_cyl, true_nm, ecu_nm;
    double omega, kmh, cam_deg;
    double twist, disc, accel, shaft_nm, net_nm;
    double cam_to[2], cam_at[2];
    s64 ms, sp, tick, cyl, locked, now;
    /* in */
    double extra_nm, brake_n, clutch_nm, pedal, want[2];
    double nm, charge;
    s64 gear, free, sw, cams, state, idle, has_charge, hook, todo;
    /* the car and the driveline */
    double volume, area, breathing, motor_tau_ms, map_lag_ms, stop;
    double inertia, mass, burn, friction, drag_nm, gain, road_n, fuel_base, fuel_per_deg;
    double hz, damping, slack, disc_inertia;
    s64 has_cam, late_max;
    /* fixed */
    double w, pi, cam_lag, drag, kmh_per_krpm[8];
    s64 kind, delay;
    s32 n10, n100, nseg, ntimer; u8 tasks10[64], tasks100[64], tasks_seg[64], skip[256];
    s32 timer[8][4]; s32 queue[3][2]; u32 table;
    Curve cam_curve, psi_b, psi_k;
    Table forward, inverse, area_map, cam_map[2];
    /* queues: dead time of the throttle motor, torque that comes later, injections */
    s32 n_dead, n_late, n_fired, n_hist, n_new, failed; double dead[DEAD + 16], late[LATE + 16], hist[SEGMENTS]; s32 fired[AXIS + SEGMENTS];
} L;

API int plant_size(void) { return sizeof(L); }

/* ---- the ECU's memory, as cpu.py's c[...], c.s[...] and c.bit() ------------------------------------------------------------------------ */
#define B(a) (s->mem[a])
static inline u16 rw(S *s, u32 a) { return s->mem[a] | s->mem[a + 1] << 8; }
static inline s16 rs(S *s, u32 a) { return (s16)rw(s, a); }
static inline void ww(S *s, u32 a, s64 v) { s->mem[a] = v & 0xFF; s->mem[a + 1] = v >> 8 & 0xFF; }
static inline void bit(S *s, u32 a, int n, int v) { u16 w = rw(s, a); ww(s, a, v ? w | 1 << n : w & ~(1 << n)); }
static inline s64 rnd(double x) { return (s64)rint(x); }                                    /* Python's round(): halves to even */

#define TRY(x) do { if (x) return FAILED; } while (0)
static int call(L *l, S *s, u32 addr, u32 limit) { int e = run(s, addr, 0, limit); if (e) l->failed = addr; return e; }

/* ---- v2_model.interpolate, interpolate2, powertrain.surface, calsim.engine.interp --------------------------------------------------------- */
static inline int right(const double *x, int n, double v) { int i = 0; while (i < n && x[i] <= v) i++; return i; }        /* bisect_right */
static inline double interpolate(const double *x, const double *y, int n, double v) {
    if (v <= x[0]) return y[0];
    if (v >= x[n - 1]) return y[n - 1];
    int i = right(x, n, v) - 1;
    return y[i] + (y[i + 1] - y[i]) * (v - x[i]) / (x[i + 1] - x[i]);
}
static double interpolate2(const Table *t, double x, double y) {
    if (x <= t->x[0]) return interpolate(t->y, t->z[0], t->ny, y);
    if (x >= t->x[t->nx - 1]) return interpolate(t->y, t->z[t->nx - 1], t->ny, y);
    int i = right(t->x, t->nx, x) - 1;
    double a = interpolate(t->y, t->z[i], t->ny, y);
    return a + (interpolate(t->y, t->z[i + 1], t->ny, y) - a) * (x - t->x[i]) / (t->x[i + 1] - t->x[i]);
}
static double base_nm(L *l, double rpm, s64 charge) { return rint(interpolate2(&l->forward, (s64)rpm >> 5, charge)) / 32; }
static double charge_of(L *l, double rpm, double nm) {
    double torque = rint((double)((rnd(32 * nm) >> 1) * 2) / 1);
    return rint(interpolate2(&l->inverse, (s64)rpm >> 5, torque > 0 ? torque : 0));
}
static double interp(const Curve *c, double v) { return interpolate(c->x, c->y, c->n, v); }

/* ---- airloop.py ---------------------------------------------------------------------------------------------------------------------------- */
static int segment(L *l, S *s);

static int air_ms(L *l, S *s) {
    l->dead[l->n_dead + l->n_new] = (double)l->sp;
    l->plate += (l->dead[l->n_new++] - l->plate) / l->motor_tau_ms;
    l->map += (l->p - l->map) / l->map_lag_ms;
    double up = rw(s, 0xE098) ? rw(s, 0xE098) : rw(s, 0xD74E);
    double open = l->plate - l->stop; open = open > 0.0 ? open : 0.0;
    double area = interpolate2(&l->area_map, open, l->rpm / 32) * l->area * rw(s, 0xD6F4) / 65536;
    double ratio = l->p * 65536 / up; ratio = ratio > 0 ? ratio : 0; ratio = ratio < 65535 ? ratio : 65535;
    int i = right(l->psi_b.x, l->psi_b.n, (double)(s64)ratio) - 1; i = i > 0 ? i : 0;
    double inflow = area * (l->psi_b.y[i] - l->psi_k.y[i] * ratio / 65536) / 2048 * up / 2048; inflow = inflow > 0.0 ? inflow : 0.0;
    double slope = rw(s, 0xE096), offset = rw(s, 0xE094);
    double flow = (l->p * slope / 2048 - offset) * l->breathing; l->flow_cyl = flow > 0.0 ? flow : 0.0;
    l->p += (inflow - l->flow_cyl) * (rw(s, 0xD74C) / l->volume) / 16384 * 500 / 16384;
    l->p = l->p < 500.0 ? 500.0 : l->p; l->p = up - 1 < l->p ? up - 1 : l->p;
    l->phase += l->rpm / 30000;
    l->ms++;
    if (l->phase >= 1) {
        l->phase -= 1;
        l->true_charge = l->flow_cyl * 0xC000 / (l->rpm * 4);
        ww(s, 0xD0BA, rnd(l->plate));
        ww(s, 0xE0DA, rnd(l->map));
        TRY(call(l, s, 0xC4A38, 200000));
        l->hist[l->n_hist++] = l->true_charge;
        if (l->hook) return HOOK;
        if (l->kind != AIR) return segment(l, s);
    }
    return 0;
}

/* AirLoop.step. After HOOK the caller runs its own segment() and calls again with what is left in todo. */
API int air_step(L *l, S *s) {
    if (l->todo == 10) {
        double rpm = l->rpm, t = rint(7500000 / rpm);
        ww(s, 0xE15A, rnd(rpm)); s64 r = (s64)rpm >> 5; B(0xCADA) = r < 255 ? r : 255;
        ww(s, 0xE15C, t < 65535 ? (s64)t : 65535);
        bit(s, 0xFD3A, 8, 0); bit(s, 0xFD3A, 9, 0);
        bit(s, 0xFDBE, 2, l->idle);
        B(0xCC01) = l->idle ? 2 : l->state;
        if (l->ms % 1000 == 0) { TRY(call(l, s, 0xC5C16, 200000)); TRY(call(l, s, 0xC4CF2, 200000)); }
        TRY(call(l, s, 0xC4C08, 200000));
        ww(s, 0xE50A, l->has_charge ? rnd(l->charge) : (s64)charge_of(l, rpm, l->nm));
        ww(s, 0xD0BC, rnd(l->plate));
        TRY(call(l, s, 0xD06A0, 200000));
        l->sp = rw(s, 0xE4B2);
    }
    while (l->todo) { l->todo--; int e = air_ms(l, s); if (e) return e; }
    l->true_nm = base_nm(l, l->rpm, rnd(l->true_charge));
    l->ecu_nm = base_nm(l, l->rpm, rw(s, 0xD6DE));
    return 0;
}

/* ---- engineloop.py: firmware side ----------------------------------------------------------------------------------------------------------- */
static int task(L *l, S *s, int i) {
    TRY(call(l, s, rw(s, l->table + 4 * i) | rw(s, l->table + 4 * i + 2) << 16, 2000000));
    for (int q = 0; q < 3; q++) {                                                                  /* jobs it queued for other tasks */
        u32 idx = l->queue[q][0], buf = l->queue[q][1];
        while (B(idx) != B(idx + 1)) {
            int j = B(buf + B(idx));
            B(idx) = (B(idx) + 1) & 63;
            if (!l->skip[j]) TRY(task(l, s, j));
        }
    }
    return 0;
}
static int timers(L *l, S *s) {
    for (int k = 0; k < l->ntimer; k++) {
        const s32 *t = l->timer[k];                                                                /* every, table, words, n */
        if (l->tick % t[0]) continue;
        for (int i = 0; i < t[3]; i++) {
            int v = rw(s, t[2] + 2 * i);
            if (v) { ww(s, t[2] + 2 * i, v - 1); if (v == 1) TRY(call(l, s, rw(s, t[1] + 4 * i) | rw(s, t[1] + 4 * i + 2) << 16, 2000000)); }
        }
    }
    return 0;
}
static void pedal(L *l, S *s) {
    static const u32 sensor[2][4] = {{0xF9BC, 0x703F4, 0x703F8, 0xE446}, {0xF9BA, 0x703F5, 0x703F9, 0xE448}};
    for (int k = 0; k < 2; k++) {
        const u32 *q = sensor[k]; double lo = B(q[1]) * 4 + B(q[2]), hi = rw(s, q[3]);
        ww(s, q[0], l->pedal > 0 ? rnd(lo + l->pedal / 100 * (hi - lo)) : B(q[1]) * 4);
    }
}
static int engine_segment(L *l, S *s) {
    l->cyl = B(0x93552 + l->cyl);
    s64 t = rnd(5625000 / (l->rpm > 60 ? l->rpm : 60)); double u = rint(22.5e6 / (l->rpm > 350 ? l->rpm : 350));
    ww(s, 0xF730, t & 0xFFFF); ww(s, 0xF732, t >> 16);
    ww(s, 0xF744, u < 65535 ? (s64)u : 65535);
    B(0xCD43) = l->cyl;
    for (int i = 0; i < l->nseg; i++) if (l->tasks_seg[i] != 0x5B) TRY(task(l, s, l->tasks_seg[i]));
    return 0;
}
static int cut_segment(L *l, S *s) {
    u8 heads[3][2];
    for (int q = 0; q < 3; q++) { heads[q][0] = B(l->queue[q][0]); heads[q][1] = B(l->queue[q][0] + 1); }
    TRY(call(l, s, 0xD5812, 2000000));
    for (int q = 0; q < 3; q++) { B(l->queue[q][0]) = heads[q][0]; B(l->queue[q][0] + 1) = heads[q][1]; }
    TRY(engine_segment(l, s));
    int req = rw(s, 0xF6C2), pat = rw(s, 0xF6E8);
    if (req != pat) {
        if (req & 0x8000) { req &= 0x7FFF; ww(s, 0xF6C2, req); ww(s, 0xF6E6, 0x80); }
        ww(s, 0xF6E8, pat = req);
    }
    int rot = rw(s, 0xF6E6) & 0xFF; rot = rot ? rot : 0x80;
    ww(s, 0xF6E6, rot >> 1 ? rot >> 1 : 0x80);
    l->fired[l->n_fired++] = rot & pat ? 0 : 1;
    l->now = l->fired[l->n_fired - 1 - l->delay];
    return 0;
}

/* ---- driveloop.py ---------------------------------------------------------------------------------------------------------------------------- */
static double clamp01(double x) { x = x > 0.0 ? x : 0.0; return x < 1.0 ? x : 1.0; }
static void cams(L *l, S *s) {
    static const double lo[2] = {240, 190}, hi[2] = {420, 340};
    double r = l->rpm > 500.0 ? l->rpm : 500.0, dt = 30 / (l->rpm > 300 ? l->rpm : 300), load = rw(s, 0xE50A), want[2] = {160, 144};
    if (B(0xCC01) == 3) for (int i = 0; i < 2; i++) want[i] = interpolate2(&l->cam_map[i], r, load);
    for (int i = 0; i < 2; i++) {
        double rate = lo[i] + (hi[i] - lo[i]) * clamp01((r - 1000) / 1000);
        double d = want[i] - l->cam_to[i]; d = d > -rate * dt ? d : -rate * dt; d = d < rate * dt ? d : rate * dt;
        l->cam_to[i] += d;
        double k = dt / .10; k = k < 1.0 ? k : 1.0;
        l->cam_at[i] += (l->cam_to[i] - l->cam_at[i]) * k;
    }
    B(0xD534) = rnd(l->cam_at[0]); B(0xD668) = l->cam_at[1] > 163 ? 171 : rnd(l->cam_at[1]);
}
static int segment(L *l, S *s) {
    if (l->kind == ENGINE) return engine_segment(l, s);
    TRY(cut_segment(l, s));
    if (l->kind >= DRIVE) {
        B(0xCD26) = 0;
        bit(s, 0xFD4C, 1, B(0xC92F) != 0);
        if (l->cams) cams(l, s);
    }
    return 0;
}
static void car_inputs(L *l, S *s) {
    int on = l->gear > 0 && l->locked, slip = l->gear > 0 && !l->locked;
    u8 keep[3] = {B(0xCBC2), B(0xCBC3), B(0xCBC5)}; int k13 = rw(s, 0xFD40) >> 13 & 1;
    B(0xCBC6) = rnd(l->kmh); ww(s, 0xD1AC, rnd(l->kmh * 128));
    B(0xCBC5) = on ? l->gear : 0;
    bit(s, 0xFD40, 13, on); bit(s, 0xFD40, 7, slip);
    ww(s, 0xCC60, 0);
    if (l->kind >= DRIVE) B(0xCBC2) = B(0xCBC3) = on ? l->gear : 0;
    if (l->kind == GEAR) {
        int pressed = l->sw >= 0 ? l->sw : slip;
        B(0xCBC2) = keep[0]; B(0xCBC3) = keep[1]; B(0xCBC5) = keep[2];
        bit(s, 0xFD40, 13, k13); bit(s, 0xFD40, 7, pressed); bit(s, 0xFDC4, 5, pressed); bit(s, 0xFD36, 7, 1);
        B(0xC8B4) = 100;
        ww(s, 0xD160, rnd(l->kmh * 0x42B / 100));
    }
}

/* ---- the engine and the car -------------------------------------------------------------------------------------------------------------------- */
static double indicated(L *l, S *s) {
    double eff = (double)rw(s, 0xE764) / 32768 * rw(s, 0xE670) / 32768, nm = base_nm(l, l->rpm, rnd(l->true_charge)) * eff * l->burn;
    if (l->gain != 1.0 && l->n_late && B(0xCC01) == 3) nm = 22 + (l->late[l->n_late > l->late_max ? l->n_late - l->late_max : 0] - 22) * l->gain;
    return l->kind >= CUT ? nm * l->now : nm;
}
static double drag(L *l, S *s) {
    double cam = 0.0, over = l->rpm - 2100;
    if (l->has_cam && B(0xCC01) == 3) cam = l->fuel_base + l->fuel_per_deg * l->cam_deg + l->drag * (over > 0.0 ? over : 0.0);
    return (double)-rs(s, 0xE646) / 32 * l->friction + l->drag_nm + l->extra_nm + cam;
}
static void later(L *l, S *s) {
    l->late[l->n_late++] = base_nm(l, l->rpm, rnd(l->true_charge)) * rw(s, 0xE764) / 32768 * rw(s, 0xE670) / 32768 * l->burn;
}
static void engine_crank(L *l, S *s) {
    if (l->rpm < 60) { l->omega = l->rpm = 0.001; return; }
    later(l, s);
    double nm = indicated(l, s) - drag(l, s), r = l->gear ? l->kmh_per_krpm[l->gear - 1] / 3.6 / (1000 * l->w) : 0.0;
    if (!l->gear) {
        l->locked = 0;
        l->omega += nm / l->inertia * .001;
        double v = l->kmh - (l->road_n + l->brake_n) / l->mass * .0036; l->kmh = v > 0.0 ? v : 0.0;
    }
    else {
        double wheel = l->kmh / 3.6 / r, resist = (l->kmh > .1 ? l->road_n : 0.0) + l->brake_n;
        if (l->locked) {
            l->omega += (nm - resist * r) / (l->inertia + l->mass * r * r) * .001;
            l->kmh = l->omega * r * 3.6;
            if (l->clutch_nm <= 0) l->locked = 0;
        }
        else {
            int sign = l->omega > wheel ? 1 : -1;
            double new = l->omega + (nm - sign * l->clutch_nm) / l->inertia * .001;
            double v = l->kmh + (sign * l->clutch_nm / r - resist) / l->mass * .0036; l->kmh = v > 0.0 ? v : 0.0;
            if ((new - l->kmh / 3.6 / r) * sign <= 0 && l->clutch_nm > 0) l->locked = 1;
            l->omega = new;
        }
    }
    l->omega = l->omega < 0.0 ? 0.0 : l->omega;
    l->rpm = l->omega / l->w;
}
static double per_rad(L *l, s64 gear) { return l->kmh_per_krpm[gear - 1] / 3.6 / (1000 * l->w); }
static void drive_crank(L *l, S *s) {
    if (!l->free) {
        double a = l->want[0], b = l->want[1];
        later(l, s);
        l->net_nm = indicated(l, s) - drag(l, s);
        l->omega += (b - a) / 10;
        l->rpm = l->omega / l->w;
        return;
    }
    if (!l->gear) { l->net_nm = indicated(l, s) - drag(l, s); engine_crank(l, s); return; }
    /* _spring */
    double J = l->inertia, m = l->mass, r2 = per_rad(l, 2), r = per_rad(l, l->gear);
    double k2 = pow(2 * l->pi * l->hz, 2) / (1 / J + 1 / (m * r2 * r2)), k = k2 * pow(r / r2, 2);
    double c = 2 * l->damping * sqrt(k / (1 / J + 1 / (m * r * r))), slack = l->slack * r2 / r, dt = .001;
    later(l, s);
    double nm = l->net_nm = indicated(l, s) - drag(l, s), wheel = l->kmh / 3.6 / r;
    double x = l->twist > slack / 2 ? l->twist - slack / 2 : l->twist < -slack / 2 ? l->twist + slack / 2 : 0.0;
    double sh = x != 0 ? k * x + c * (l->disc - wheel) : 0.0;
    if (x > 0) sh = sh < 0.0 ? 0.0 : sh; else sh = sh > 0.0 ? 0.0 : sh;
    if (l->locked) {
        double slip = nm - (nm - sh) * J / (J + l->disc_inertia);
        if (fabs(slip) > l->clutch_nm) l->locked = 0;
    }
    if (l->locked) {
        l->omega += (nm - sh) / (J + l->disc_inertia) * dt;
        l->disc = l->omega;
    }
    else {
        int sign = l->omega > l->disc ? 1 : -1;
        double o = l->omega + (nm - sign * l->clutch_nm) / J * dt, d = l->disc + (sign * l->clutch_nm - sh) / l->disc_inertia * dt;
        if ((o - d) * sign <= 0 && l->clutch_nm > 0) { l->locked = 1; o = (o * J + d * l->disc_inertia) / (J + l->disc_inertia); d = o; }
        l->omega = o; l->disc = d;
    }
    l->twist += (l->disc - wheel) * dt;
    double resist = (l->kmh > .1 ? l->road_n : 0.0) + l->brake_n;
    l->shaft_nm = sh; l->accel = sh / r / m;
    double v = l->kmh + (sh / r - resist) / m * .0036; l->kmh = v > 0.0 ? v : 0.0;
    l->omega = l->omega < 0.0 ? 0.0 : l->omega;
    l->rpm = l->omega / l->w;
}

/* EngineLoop.step in the parts that engine_run takes turns with: up to the tasks, then the engine */
static int before(L *l, S *s) {
    pedal(l, s);
    car_inputs(l, s);
    s64 adc = rnd(l->plate * 1024 / 14349);
    ww(s, 0xF9C0, 100 + adc); ww(s, 0xF9BE, 900 - adc);
    ww(s, 0xE494, 100); ww(s, 0xE496, 900);
    ww(s, 0xD0BC, rnd(l->plate));
    B(0xCD3A) = 140;
    if (l->tick % 100 == 0) { TRY(call(l, s, 0xC5C16, 200000)); TRY(call(l, s, 0xC4CF2, 200000)); }
    TRY(call(l, s, 0xC4C08, 200000));
    return timers(l, s);
}
static int engine(L *l, S *s) {
    l->sp = rw(s, 0xE4B2);
    l->cam_deg += (interp(&l->cam_curve, (double)rs(s, 0xCFFC) / 32) - l->cam_deg) * .01 / l->cam_lag;
    for (int i = 0; i < 10; i++) {
        if (l->rpm > 60) TRY(air_ms(l, s));
        if (l->kind >= DRIVE) drive_crank(l, s); else engine_crank(l, s);
    }
    l->tick++;
    l->true_nm = indicated(l, s); l->ecu_nm = (double)rs(s, 0xCFF2) / 32;
    return 0;
}
API int engine_step(L *l, S *s) {
    TRY(before(l, s));
    for (int i = 0; i < l->n10; i++) TRY(task(l, s, l->tasks10[i]));
    if (l->tick % 10 == 0) for (int i = 0; i < l->n100; i++) TRY(task(l, s, l->tasks100[i]));
    return engine(l, s);
}

/* Several engines at once, each with a job: a pedal byte held still (kind ENGINE, firmware.hold), or a recorded movement (kind GEAR, firmware.replays).
 * They take turns task by task: each still does the same things in the same order, but the processor finds the code of the task at hand in its cache from
 * the engine before. What a job does before each step is a copy, too: of the Python loops in firmware.py. */
typedef struct { double omega, kmh, foot; s32 loss, ratio, down, lead, lead_loss, unused; } Move;                                    /* 10 ms of a movement */
typedef struct { double foot, zero, kmh, stop; s64 sport, steps, gear; const Move *moves; double *out; s64 done; } Job;         /* both: same order as native.py */
#define LANES 16

static void held(L *l, S *s, const Job *j) {
    if (j->kmh > 0) l->kmh = j->kmh;
    bit(s, 0xFD32, 14, j->sport);
    l->pedal = j->foot / (rw(s, 0xE446) - j->zero);
}
static void moved(L *l, S *s, const Job *j) {
    const Move *m = &j->moves[j->done];
    if (m->lead) { ww(s, 0xE648, m->lead_loss); ww(s, 0xE4DC, rw(s, 0xE4DE)); }
    int fan = rs(s, 0xE632) - m->loss - rs(s, 0xE646);
    ww(s, 0xE632, fan < -960 ? -960 : fan > 960 ? 960 : fan);
    bit(s, 0xFD32, 14, j->sport);
    l->sw = m->down;
    if (!m->down) {
        ww(s, 0xE690, m->ratio); ww(s, 0xE692, m->ratio);
        B(0xC7F4) = B(0xCBC5) = B(0xCBC2) = B(0xCBC3) = j->gear;
        bit(s, 0xFD40, 13, j->gear > 0);
    }
    l->free = 0; l->want[0] = l->omega; l->want[1] = m->omega;
    l->gear = j->gear; l->locked = j->gear && !m->down; l->kmh = m->kmh;
    l->pedal = m->foot / (rw(s, 0xE446) - j->zero);
}
static void between(L *l) {                                                                                       /* what _take and _give do in native.py */
    memmove(l->dead, l->dead + l->n_new, l->n_dead * sizeof(double)); l->n_new = 0;
    int over = l->n_late - (int)l->late_max;
    if (over > 0) { memmove(l->late, l->late + over, l->late_max * sizeof(double)); l->n_late = l->late_max; }
    if (l->n_hist > 8) { memmove(l->hist, l->hist + l->n_hist - 8, 8 * sizeof(double)); l->n_hist = 8; }
    if (l->kind >= CUT) { memmove(l->fired, l->fired + l->n_fired - l->delay, l->delay * sizeof(s32)); l->n_fired = l->delay; }
}

API int engine_run(int lanes, L **all, S **machines, Job *jobs) {
    int at[LANES], n = lanes;
    for (int k = 0; k < n; k++) { at[k] = k; jobs[k].done = 0; }
#define EVERY(what) for (int k = 0; k < n; k++) { L *l = all[at[k]]; S *s = machines[at[k]]; Job *j = &jobs[at[k]]; (void)s; (void)j; what; }
    while (n) {
        EVERY({ if (j->moves) moved(l, s, j); else held(l, s, j); TRY(before(l, s)); })
        for (int i = 0; i < all[at[0]]->n10; i++) EVERY(TRY(task(l, s, l->tasks10[i])))
        for (int i = 0; i < all[at[0]]->n100; i++) EVERY(if (l->tick % 10 == 0) TRY(task(l, s, l->tasks100[i])))
        EVERY(TRY(engine(l, s)))
        int left = 0;
        EVERY({
            between(l);
            if (j->moves) { double *o = j->out + 3 * j->done; o[0] = rs(s, 0xE4EA) / 32.0; o[1] = rs(s, 0xE58A) / 32.0; o[2] = rs(s, 0xCFF2) / 32.0; }
            else j->out[j->done] = l->rpm;
            if (++j->done < j->steps && l->rpm <= j->stop) at[left++] = at[k];
        })
        n = left;
    }
    return 0;
}
