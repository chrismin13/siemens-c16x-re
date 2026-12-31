/* Infineon C166/C167 instruction-set interpreter, enough to run the subroutines of the Simtec 75 firmware, and the switch between it and the
 * translated program. What the instructions do is in c166_ops.h; jumps and calls are here (and once more in translate.py, for the translation).
 * Built and loaded by cpu.py; checked by test_emu.py against Ghidra's listing and the Python replicas of the firmware, by test_speed.py against
 * the translated program.
 */
#define AOT 0
#include "c166_ops.h"

/* the translated program: written by translate.py, empty without it */
extern const entry_t aot_entry[]; extern const u32 aot_range[][2]; extern const u32 aot_n; extern const translated aot_fn[];
static u16 slot[MEM / 2];                                  /* entry address / 2 -> number of the translated function + 1 */
__attribute__((constructor)) static void fill(void) { for (u32 i = 0; i < aot_n; i++) slot[aot_entry[i].entry >> 1] = i + 1; }

/* Compare the code in memory with the program that was translated (cpu.py calls it whenever something is loaded). Returns the functions that differ. */
API int check_code(S *s, const u8 *ref, u32 base, u32 size) {
    if (!memcmp(s->mem + base, ref, size)) { memset(s->changed, 0, FUNCTIONS); return 0; }
    int n = 0;
    for (u32 i = 0; i < aot_n; i++) {
        int bad = 0;
        for (u32 k = aot_entry[i].ranges; k < aot_entry[i].ranges + aot_entry[i].n; k++)
            bad |= memcmp(s->mem + aot_range[k][0], ref + aot_range[k][0] - base, aot_range[k][1] - aot_range[k][0]) != 0;
        n += s->changed[i] = bad;
    }
    return n;
}

static const u8 length[256] = {                            /* instruction length in bytes, 0 = not an instruction */
#define R0(l) 2, 2, 4, 4, 4, 4, 4, 4, 2, 2, l, 2, 2, 2, 2, 2,
    R0(4) R0(4) R0(4) R0(4)
    2, 2, 4, 4, 0, 0, 4, 4, 2, 2, 4, 2, 2, 2, 2, 2,        /* 40 */
    R0(4) R0(4) R0(4)
    2, 2, 4, 0, 4, 0, 4, 4, 2, 2, 4, 0, 0, 2, 2, 2,        /* 80 */
    2, 2, 4, 0, 4, 0, 4, 4, 2, 2, 4, 2, 2, 2, 2, 2,
    2, 2, 4, 0, 4, 4, 4, 4, 2, 2, 4, 2, 2, 2, 2, 2,
    2, 2, 4, 0, 4, 4, 4, 4, 2, 2, 4, 2, 2, 2, 2, 2,
    2, 0, 4, 0, 4, 4, 4, 0, 2, 2, 4, 2, 2, 2, 2, 2,        /* C0 */
    2, 2, 4, 0, 4, 4, 4, 4, 2, 2, 4, 2, 2, 2, 2, 2,
    2, 2, 4, 0, 4, 0, 4, 4, 2, 2, 4, 2, 2, 2, 2, 2,
    2, 2, 4, 4, 4, 0, 4, 4, 2, 0, 4, 2, 2, 2, 2, 2,
};
API int oplen(u8 op) { return length[op]; }

#define SEG (s->pc & 0xFF0000)
#define NEAR(a) (s->pc = SEG | ((a) & 0xFFFF))
static u64 steps;
API u64 stepped(void) { return steps; }                       /* for check.py */
static int step(S *s) {
    u32 a = s->pc & (MEM - 1); const u8 op = s->mem[a], b1 = s->mem[a + 1], b2 = s->mem[a + 2], b3 = s->mem[a + 3];
    const int len = length[op], hi = op >> 4;
    int e0 = s->ext_n, r0 = s->extr_n;
    const int xk = e0 ? s->ext_kind : -1, xr = r0 != 0; const u32 xb = s->ext_base;
    F local = {0}, *const f = &local;
    if (UNLIKELY(!len)) return BAD_OPCODE;
    if (UNLIKELY(s->track)) s->seen[a] |= 4;
    NEAR(s->pc + len);
    s->count++; steps++;
    switch (op) {
#define CASE(o, call) case o: call; break;
    OPS(CASE)
#define J(h) case 0x##h##D:
    J(0) J(1) J(2) J(3) J(4) J(5) J(6) J(7) J(8) J(9) J(A) J(B) J(C) J(D) J(E) J(F)
        if (COND(hi)) {
            if (UNLIKELY(s->track && hi)) s->seen[a] |= 8;
            NEAR(s->pc + 2 * (s8)b1);
        } else if (UNLIKELY(s->track && hi)) {
            s->seen[a] |= 16;
        }
        break;
    case 0x8A: case 0x9A: case 0xAA: case 0xBA: { int q = b3 >> 4, v = GETBIT(b1, q), want = hi == 8 || hi == 10;       /* JB JNB JBC JNBS */
        if (v == want) {
            if (UNLIKELY(s->track)) s->seen[a] |= 8;
            if (hi >= 10) SETBIT(b1, q, !v);
            NEAR(s->pc + 2 * (s8)b2);
        } else if (UNLIKELY(s->track)) {
            s->seen[a] |= 16;
        }
        if (hi >= 10) setf(s, f, v, 0, 0, !v, 0);
        break; }
    case 0xEA: if (COND(N)) NEAR(W); break;
    case 0xFA: s->pc = (u32)b1 << 16 | W; break;
    case 0x9C: if (COND(N)) NEAR(RW(M)); break;
    case 0xCA: if (COND(N)) { push(s, f, (u16)s->pc); NEAR(W); } break;
    case 0xAB: if (COND(N)) { push(s, f, (u16)s->pc); NEAR(RW(M)); } break;
    case 0xBB: push(s, f, (u16)s->pc); NEAR(s->pc + 2 * (s8)b1); break;
    case 0xDA: push(s, f, s->pc >> 16); push(s, f, (u16)s->pc); s->pc = (u32)b1 << 16 | W; break;
    case 0xE2: push(s, f, GETREGW); push(s, f, (u16)s->pc); NEAR(W); break;
    case 0xCB: NEAR(pop(s, f)); break;
    case 0xDB: { u16 ip = pop(s, f); s->pc = (u32)(pop(s, f) & 0xFF) << 16 | ip; break; }
    case 0xEB: { u16 ip = pop(s, f), v = pop(s, f); SETREGW(v); MOVF(v, 1); NEAR(ip); break; }
    case 0x9B: return TRAPPED;
    case 0xD1: case 0xD7: case 0xDC: { int k = b1 >> 6, num = (b1 >> 4 & 3) + 1;
        if (op == 0xD1) { if (k & 2) s->extr_n = num + 1; }
        else { u16 v = op == 0xD7 ? W : RW(M); s->ext_kind = k & 1; s->ext_base = k & 1 ? (u32)(v & 0x3FF) << 14 : (u32)(v & 0xFF) << 16; s->ext_n = num + 1; if (k & 2) s->extr_n = num + 1; }
        e0 = s->ext_n; r0 = s->extr_n; break; }
    default: return BAD_OPCODE;                            /* IDLE PWRDN SRST RETI and undefined */
    }
    if (e0) s->ext_n = e0 - 1;
    if (r0) s->extr_n = r0 - 1;
    return f->fault;
}

/* Is the CPU in the state that translated code takes for granted? */
static int usual(S *s) {
    u16 sp = m16(s, SPR);
    return !s->ext_n && !s->extr_n && m16(s, DPP) == DPP0 && m16(s, DPP + 2) == DPP1 && m16(s, DPP + 4) == DPP2 && m16(s, DPP + 6) == DPP3 && m16(s, CPR) == CP0
        && !(sp & 1) && sp > 0xF100 && sp <= CP0;
}

/* Run until pc is stop with the stack back at sp, with translated functions where there are any. For a call out of translated code (`inner`) it also
 * ends when the routine has thrown away its return address: then the callers have to be left, too. */
static int go(S *s, u32 stop, u16 sp, int inner) {
    int handed = 0;                                       /* the interpreter does the instruction it was handed, even where a translated function starts */
    while (s->pc != stop || m16(s, SPR) != sp) {
        if (inner && m16(s, SPR) > sp) return ELSEWHERE;
        u32 at = s->pc, i = at < MEM ? slot[at >> 1] : 0; int r;
        if (i && !handed && !(at & 1) && !s->changed[i - 1] && s->count < s->soft_count && usual(s)) {
            r = aot_fn[i - 1](s);
            if (r == FAULT) return FAULT;
            handed = r == HAND_OVER;
        }
        else if ((r = step(s))) { s->fault_pc = at; s->error = r; return FAULT; }
        else handed = 0;
        if (s->count > s->stop_count) { s->fault_pc = s->pc; s->error = LIMIT; return FAULT; }
    }
    return usual(s) ? DONE : ELSEWHERE;
}
int until(S *s, u32 stop, u16 sp) { return go(s, stop, sp, 1); }

/* Run the subroutine at addr until it returns. near: it ends with RET (called by CALLA) instead of RETS. */
int run(S *s, u32 addr, int near, u32 limit) {
    u16 sp = m16(s, SPR); F f = {0};
    s->ext_n = s->extr_n = 0;
    s->stop_count = s->count + limit;
    s->soft_count = s->track || s->interpret || limit < 20000 ? 0 : s->stop_count - 20000;
    if (!near) push(s, &f, 0xFF);
    push(s, &f, 0xFFFE);
    s->pc = addr;
    if (go(s, near ? (addr & 0xFF0000) | 0xFFFE : 0xFFFFFE, sp, 0) != FAULT) return OK;
    setsfr(s, SPR, sp);
    return s->error;
}
