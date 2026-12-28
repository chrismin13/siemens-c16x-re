/* What every C166 instruction does. Included twice: with AOT 0 by the interpreter (c166.c), with AOT 1 by the C code that translate.py writes for
 * the ECU's program. So there is one description of the CPU, and the translated program cannot differ from the interpreted one in it.
 *
 * Flat 1 MB memory (segments 0-F), registers live in memory where the CPU keeps them (GPRs at CP, SFRs at 0xFExx/0xFFxx).
 * No interrupts, PEC, peripherals or cycle timing. Encodings and flags: Siemens/Infineon "C166 Family Instruction Set Manual".
 *
 * AOT 1 takes for granted what the interpreter reads from memory each time: DPP0-3 and CP as cpu.py sets them (c166.c checks before it enters
 * translated code). Instructions that change those registers are not translated, except DPP0, which the map routines point at their table and
 * set back (`dpp0` below). An instruction that goes through a pointer is looked at before it starts (`unusual`): if the pointer is odd or hits flash
 * or a CPU register, the interpreter does it. So the accesses themselves (P16 ...) need no checks. The flags are in local variables and go back to
 * PSW when it is read and when the function ends.
 */
#include <stdint.h>
#include <string.h>
#include "machine.h"

#define INL static inline __attribute__((always_inline))
#define UNLIKELY(x) __builtin_expect(!!(x), 0)

INL u16 m16(S *s, u32 a) { u16 v; memcpy(&v, s->mem + a, 2); return v; }                         /* little endian host */
INL void p16(S *s, u32 a, u16 v) { memcpy(s->mem + a, &v, 2); }

#if AOT
typedef struct { int n, c, v, z, e, fault; const int dpp0; u16 g[16]; } F;                       /* dpp0: this function changes DPP0; g: R0-R15 */
#define FN f->n
#define FC f->c
#define FV f->v
#define FZ f->z
INL void setf(S *s, F *f, int n, int c, int v, int z, int e) { f->n = n; f->c = c; f->v = v; f->z = z; f->e = e; }
INL int is_e(S *s, F *f) { return f->e; }
INL void flags_out(S *s, F *f) { s->mem[PSW] = (s->mem[PSW] & ~31) | f->n | f->c << 1 | f->v << 2 | f->z << 3 | f->e << 4; }
INL int flags_of(F *f, const int m) { return (m & 1 ? f->n : 0) | (m & 2 ? f->c << 1 : 0) | (m & 4 ? f->v << 2 : 0) | (m & 8 ? f->z << 3 : 0) | (m & 16 ? f->e << 4 : 0); }
/* The ways out that are hardly ever taken. As calls of cold functions gcc puts them, and what leads to them, away from the rest: a step runs through most
 * of the program once, so how fast the processor gets at the code is what counts. */
#define COLD __attribute__((cold, noinline))
COLD static int leave(S *s, u32 at, int flags) { s->pc = at; s->mem[PSW] = (s->mem[PSW] & ~31) | flags; return HAND_OVER; }
COLD static int fail(S *s, u32 at, u32 next, int rest, int fault) { s->count -= rest; s->pc = next; s->fault_pc = at; s->error = fault; return FAULT; }
COLD static int finish(S *s, u32 stop, u16 sp) { return until(s, stop, sp); }
COLD static int instead(S *s, u32 at, u32 stop, u16 sp) { s->pc = at; return until(s, stop, sp); }
INL void flags_in(S *s, F *f) { int w = s->mem[PSW]; f->n = w & 1; f->c = w >> 1 & 1; f->v = w >> 2 & 1; f->z = w >> 3 & 1; f->e = w >> 4 & 1; }
INL int special(u32 a) { return a - 0xFE00 < 0x200; }
INL void before_read(S *s, F *f, u32 a) { if (UNLIKELY(special(a)) && a >> 1 == PSW >> 1) flags_out(s, f); }
INL void before_write(S *s, F *f, u32 a) {
    before_read(s, f, a);
    if (UNLIKELY(special(a)) && ((a >> 3 == DPP >> 3 && !(f->dpp0 && a >> 1 == DPP >> 1)) || a >> 1 == CSP >> 1 || a >> 2 == CPR >> 2)) f->fault = SFR_PTR;
}
INL void after_write(S *s, F *f, u32 a) { if (UNLIKELY(special(a)) && a >> 1 == PSW >> 1) flags_in(s, f); }
INL u32 cp(S *s) { return CP0; }
INL u32 dpp(S *s, F *f, int i) { return (u32)(m16(s, DPP) & 0x3FF) << 14; }                     /* asked for DPP0 only, see phys_ */
INL void mark(S *s, u32 a, int wr) {}
/* An access to these through a pointer is the interpreter's: odd words, R0-R15 and PSW (here in local variables), written also other CPU registers and flash.
 * Most pointers are out of the question after one comparison. */
INL int unusual(u32 a, int word, int write) {
    return UNLIKELY(word && a & 1) || (write ? UNLIKELY(a >= CP0) && (a - CP0 < 32 || a >= 0xFE00) : UNLIKELY(a - CP0 < 0x10000 - CP0) && (a - CP0 < 32 || a >> 1 == PSW >> 1));
}
#else
typedef struct { int fault; } F;
#define FN (s->mem[PSW] & 1)
#define FC (s->mem[PSW] >> 1 & 1)
#define FV (s->mem[PSW] >> 2 & 1)
#define FZ (s->mem[PSW] >> 3 & 1)
INL void setf(S *s, F *f, int n, int c, int v, int z, int e) { s->mem[PSW] = (s->mem[PSW] & ~31) | n | c << 1 | v << 2 | z << 3 | e << 4; }
INL int is_e(S *s, F *f) { return s->mem[PSW] >> 4 & 1; }
INL void before_read(S *s, F *f, u32 a) {}
INL void before_write(S *s, F *f, u32 a) {}
INL void after_write(S *s, F *f, u32 a) {}
INL u32 cp(S *s) { return m16(s, CPR); }
INL u32 dpp(S *s, F *f, int i) { return (u32)(m16(s, DPP + 2 * i) & 0x3FF) << 14; }
INL void mark(S *s, u32 a, int wr) { if (UNLIKELY(s->track)) { if (wr) s->seen[a] |= 1; else if (!(s->seen[a] & 1)) s->seen[a] |= 2; } }
#endif

INL u8 r8(S *s, F *f, u32 a) { a &= MEM - 1; before_read(s, f, a); mark(s, a, 0); return s->mem[a]; }
INL u16 r16(S *s, F *f, u32 a) {
    if (UNLIKELY(a & 1)) f->fault = ODD_WORD;                                                       /* the real CPU traps and restarts */
    a &= MEM - 2; before_read(s, f, a);
    mark(s, a, 0); mark(s, a + 1, 0); return m16(s, a);
}
INL void w8(S *s, F *f, u32 a, u8 v) {
    a &= MEM - 1; if (UNLIKELY(a >= ROM_START)) { f->fault = ROM_WRITE; return; }
    before_write(s, f, a);
    s->mem[a] = v; mark(s, a, 1); after_write(s, f, a);
}
INL void w16(S *s, F *f, u32 a, u16 v) {
    if (UNLIKELY(a & 1)) f->fault = ODD_WORD;
    a &= MEM - 2; if (UNLIKELY(a >= ROM_START)) { f->fault = ROM_WRITE; return; }
    before_write(s, f, a);
    p16(s, a, v); mark(s, a, 1); mark(s, a + 1, 1); after_write(s, f, a);
}
#if AOT                                                    /* through a pointer that is not `unusual` */
INL u8 pr8(S *s, F *f, u32 a) { return s->mem[a]; }
INL u16 pr16(S *s, F *f, u32 a) { return m16(s, a); }
INL void pw8(S *s, F *f, u32 a, u8 v) { s->mem[a] = v; }
INL void pw16(S *s, F *f, u32 a, u16 v) { p16(s, a, v); }
#else
#define pr8 r8
#define pr16 r16
#define pw8 w8
#define pw16 w16
#endif
INL void setsfr(S *s, u32 a, u16 v) { p16(s, a, v); mark(s, a, 1); mark(s, a + 1, 1); }

INL u32 gw(S *s, int n) { return (cp(s) + 2 * n) & 0xFFFF; }
INL u32 gb(S *s, int n) { return (cp(s) + n) & 0xFFFF; }
#if AOT                                                    /* in local variables; translate.py says when they come from memory (regs_in) and go back (regs_out) */
INL u16 rgw(S *s, F *f, int n) { return f->g[n]; }
INL u8 rgb(S *s, F *f, int n) { return n & 1 ? f->g[n >> 1] >> 8 : f->g[n >> 1] & 0xFF; }
INL void sgw(S *s, F *f, int n, u16 v) { f->g[n] = v; }
INL void sgb(S *s, F *f, int n, u8 v) { f->g[n >> 1] = n & 1 ? (f->g[n >> 1] & 0xFF) | v << 8 : (f->g[n >> 1] & 0xFF00) | v; }
#define EACH(X) X(0) X(1) X(2) X(3) X(4) X(5) X(6) X(7) X(8) X(9) X(10) X(11) X(12) X(13) X(14) X(15)      /* no loop: gcc would keep g[] in memory for it */
#define IN(i) if (which >> i & 1) f->g[i] = m16(s, CP0 + 2 * i);
#define OUT(i) if (which >> i & 1) p16(s, CP0 + 2 * i, f->g[i]);
INL void regs_in(S *s, F *f, const int which) { EACH(IN) }
INL void regs_out(S *s, F *f, const int which) { EACH(OUT) }
#else
INL u16 rgw(S *s, F *f, int n) { return r16(s, f, gw(s, n)); }
INL u8 rgb(S *s, F *f, int n) { return r8(s, f, gb(s, n)); }
INL void sgw(S *s, F *f, int n, u16 v) { w16(s, f, gw(s, n), v); }
INL void sgb(S *s, F *f, int n, u8 v) { w8(s, f, gb(s, n), v); }
#endif
#define RW(n) rgw(s, f, n)
#define RB(n) rgb(s, f, n)
#define SW(n, v) sgw(s, f, n, v)
#define SB(n, v) sgb(s, f, n, v)

/* An EXTP/EXTS/EXTR in force: xk -1 none, 0 segment, 1 page, base xb; xr 1: registers and bit addresses mean the extended SFR area. */
#define ARGS S *s, F *f, const int xk, const u32 xb, const int xr, const u8 b1, const u8 b2, const u8 b3
#define PASS s, f, xk, xb, xr, b1, b2, b3
#define N (b1 >> 4)
#define M (b1 & 15)
#define W ((u16)(b2 | b3 << 8))

/* 16-bit data address -> physical, through the DPPs or a running EXTP/EXTS */
INL u32 phys_(S *s, F *f, int xk, u32 xb, u16 a) {
#if AOT
    static const u32 less[4] = {DPP0 << 14, (DPP1 << 14) - 0x4000, (DPP2 << 14) - 0x8000, 0};
    if (xk < 0 && !(f->dpp0 && a < 0x4000)) return a + less[a >> 14];
#endif
    return (xk == 1 ? xb + (a & 0x3FFF) : xk == 0 ? xb + a : dpp(s, f, a >> 14) + (a & 0x3FFF)) & (MEM - 1);
}
#define phys(a) phys_(s, f, xk, xb, a)
/* the operands `reg` and the word of a bit address: from F0 on a register, else a CPU register or a bit-addressable word */
#define SFR_(xr, r) ((xr ? 0xF000u : 0xFE00u) + 2 * (r))
INL u16 getregw_(S *s, F *f, int xr, u8 r) { return r >= 0xF0 ? RW(r & 15) : r16(s, f, SFR_(xr, r)); }
INL u8 getregb_(S *s, F *f, int xr, u8 r) { return r >= 0xF0 ? RB(r & 15) : r8(s, f, SFR_(xr, r)); }
INL void setregw_(S *s, F *f, int xr, u8 r, u16 v) { if (r >= 0xF0) SW(r & 15, v); else w16(s, f, SFR_(xr, r), v); }
INL void setregb_(S *s, F *f, int xr, u8 r, u8 v) { if (r >= 0xF0) SB(r & 15, v); else w16(s, f, SFR_(xr, r), v); }  /* a byte written to an SFR clears its high byte */
#define GETREGW getregw_(s, f, xr, b1)
#define GETREGB getregb_(s, f, xr, b1)
#define SETREGW(v) setregw_(s, f, xr, b1, v)
#define SETREGB(v) setregb_(s, f, xr, b1, v)
INL u32 bitw_(int xr, u8 q) { return q >= 0x80 ? (xr ? 0xF100u : 0xFF00u) + 2 * (q & 0x7F) : 0xFD00u + 2 * q; }
INL u16 getbitw_(S *s, F *f, int xr, u8 q) { return q >= 0xF0 ? RW(q & 15) : r16(s, f, bitw_(xr, q)); }
INL void setbitw_(S *s, F *f, int xr, u8 q, u16 v) { if (q >= 0xF0) SW(q & 15, v); else w16(s, f, bitw_(xr, q), v); }
#define GETBIT(q, b) (getbitw_(s, f, xr, q) >> (b) & 1)
INL void setbit_(S *s, F *f, int xr, u8 q, int b, int v) { u16 w = getbitw_(s, f, xr, q); setbitw_(s, f, xr, q, v ? w | 1 << b : w & ~(1 << b)); }
#define SETBIT(q, b, v) setbit_(s, f, xr, q, b, v)

INL u16 add(S *s, F *f, u16 a, u16 b, int c, int sticky, int w) {
    u32 m = w ? 0xFFFF : 0xFF, t = w ? 0x8000 : 0x80, r = (u32)a + b + c; int over = r > m;
    r &= m;
    setf(s, f, (r & t) != 0, over, (~(a ^ b) & (a ^ r) & t) != 0, r == 0 && (!sticky || FZ), b == t); return r;
}
INL u16 sub(S *s, F *f, u16 a, u16 b, int c, int sticky, int w) {
    u32 m = w ? 0xFFFF : 0xFF, t = w ? 0x8000 : 0x80, r = ((u32)a - b - c) & m;
    setf(s, f, (r & t) != 0, (u32)b + c > a, ((a ^ b) & (a ^ r) & t) != 0, r == 0 && (!sticky || FZ), b == t); return r;
}
INL u16 logic(S *s, F *f, u16 r, u16 b, int w) {
    u16 t = w ? 0x8000 : 0x80;
    setf(s, f, (r & t) != 0, 0, 0, r == 0, b == t); return r;
}
INL void movf(S *s, F *f, u16 v, int w) { u16 t = w ? 0x8000 : 0x80; setf(s, f, (v & t) != 0, FC, FV, v == 0, v == t); }
#define MOVF(v, w) movf(s, f, v, w)
INL u16 alu0(S *s, F *f, u16 a, u16 b, int w) { return add(s, f, a, b, 0, 0, w); }
INL u16 alu1(S *s, F *f, u16 a, u16 b, int w) { return add(s, f, a, b, FC, 1, w); }
INL u16 alu2(S *s, F *f, u16 a, u16 b, int w) { return sub(s, f, a, b, 0, 0, w); }
INL u16 alu3(S *s, F *f, u16 a, u16 b, int w) { return sub(s, f, a, b, FC, 1, w); }
INL u16 alu4(S *s, F *f, u16 a, u16 b, int w) { return sub(s, f, a, b, 0, 0, w); }
INL u16 alu5(S *s, F *f, u16 a, u16 b, int w) { return logic(s, f, a ^ b, b, w); }
INL u16 alu6(S *s, F *f, u16 a, u16 b, int w) { return logic(s, f, a & b, b, w); }
INL u16 alu7(S *s, F *f, u16 a, u16 b, int w) { return logic(s, f, a | b, b, w); }
INL u16 shift(S *s, F *f, int op, u16 a, int n) {          /* 0 rol 1 ror 2 shl 3 shr 4 ashr */
    int c = 0, v = 0; u16 r = a;
    if (n) {
        if (op == 0 || op == 2) { c = a >> (16 - n) & 1; r = op == 0 ? a << n | a >> (16 - n) : a << n; }
        else { c = a >> (n - 1) & 1; v = (a & ((1 << (n - 1)) - 1)) != 0; r = op == 1 ? a >> n | a << (16 - n) : op == 3 ? a >> n : (u16)((s16)a >> n); }
    }
    setf(s, f, r >> 15, c, v, r == 0, 0); return r;
}
INL int cond_(S *s, F *f, int c) {
    switch (c) {
    case 0: return 1; case 1: return !(FZ | is_e(s, f)); case 2: return FZ; case 3: return !FZ; case 4: return FV; case 5: return !FV;
    case 6: return FN; case 7: return !FN; case 8: return FC; case 9: return !FC; case 10: return !(FZ | (FN ^ FV)); case 11: return FZ | (FN ^ FV);
    case 12: return FN ^ FV; case 13: return !(FN ^ FV); case 14: return !(FZ | FC); default: return FZ | FC;
    }
}
#define COND(c) cond_(s, f, c)
INL void push(S *s, F *f, u16 v) { u16 p = m16(s, SPR) - 2; setsfr(s, SPR, p); if (AOT) p16(s, p, v); else w16(s, f, p, v); }
INL void push2(S *s, F *f, u16 v, u16 w) { u16 p = m16(s, SPR) - 4; setsfr(s, SPR, p); p16(s, p + 2, v); p16(s, p, w); }
INL u32 pop2(S *s) { u16 p = m16(s, SPR); u32 ip = m16(s, p), seg = m16(s, p + 2); setsfr(s, SPR, p + 4); return (seg & 0xFF) << 16 | ip; }
INL u16 pop(S *s, F *f) { u16 p = m16(s, SPR), v = AOT ? m16(s, p) : r16(s, f, p); setsfr(s, SPR, p + 2); return v; }

/* ---- the instructions that do not jump, one function per opcode or family ------------------------------------------------------------- */
/* ADD ADDC SUB SUBC CMP XOR AND OR: h is the operation, the last digit where the operands are */
#define ALU(h, store) \
INL void op_##h##0(ARGS) { u16 r = alu##h(s, f, RW(N), RW(M), 1); if (store) SW(N, r); } \
INL void op_##h##1(ARGS) { u16 r = alu##h(s, f, RB(N), RB(M), 0); if (store) SB(N, r); } \
INL void op_##h##2(ARGS) { u16 r = alu##h(s, f, GETREGW, r16(s, f, phys(W)), 1); if (store) SETREGW(r); } \
INL void op_##h##3(ARGS) { u16 r = alu##h(s, f, GETREGB, r8(s, f, phys(W)), 0); if (store) SETREGB(r); } \
INL void op_##h##4(ARGS) { u16 r = alu##h(s, f, r16(s, f, phys(W)), GETREGW, 1); w16(s, f, phys(W), r); } \
INL void op_##h##5(ARGS) { u16 r = alu##h(s, f, r8(s, f, phys(W)), GETREGB, 0); w8(s, f, phys(W), r); } \
INL void op_##h##6(ARGS) { u16 r = alu##h(s, f, GETREGW, W, 1); if (store) SETREGW(r); } \
INL void op_##h##7(ARGS) { u16 r = alu##h(s, f, GETREGB, b2, 0); if (store) SETREGB(r); } \
INL void op_##h##8i(ARGS) { u16 r = alu##h(s, f, RW(N), M & 7, 1); if (store) SW(N, r); } \
INL void op_##h##9i(ARGS) { u16 r = alu##h(s, f, RB(N), M & 7, 0); if (store) SB(N, r); } \
INL void op_##h##8p(ARGS) { const int i = M & 3; u16 p = RW(i), v = pr16(s, f, phys(p)), r; if (M & 4) SW(i, p + 2); r = alu##h(s, f, RW(N), v, 1); if (store) SW(N, r); } \
INL void op_##h##9p(ARGS) { const int i = M & 3; u16 p = RW(i), v = pr8(s, f, phys(p)), r; if (M & 4) SW(i, p + 1); r = alu##h(s, f, RB(N), v, 0); if (store) SB(N, r); }
ALU(0, 1) ALU(1, 1) ALU(2, 1) ALU(3, 1) ALU(4, 0) ALU(5, 1) ALU(6, 1) ALU(7, 1)
INL void op_bclr(ARGS, const int hi) { int old = GETBIT(b1, hi); SETBIT(b1, hi, 0); setf(s, f, old, 0, 0, !old, 0); }
INL void op_bset(ARGS, const int hi) { int old = GETBIT(b1, hi); SETBIT(b1, hi, 1); setf(s, f, old, 0, 0, !old, 0); }
INL void op_bfld(ARGS, const int high) {
    int sh = high ? 8 : 0; u8 mask = high ? b3 : b2, d = high ? b2 : b3;
    u16 v = (getbitw_(s, f, xr, b1) & ~(mask << sh)) | d << sh; setbitw_(s, f, xr, b1, v); setf(s, f, v >> 15, 0, 0, v == 0, 0);
}
INL void op_mul(ARGS, const int sign) {
    u32 p = sign ? (u32)((s32)(s16)RW(N) * (s16)RW(M)) : (u32)RW(N) * RW(M);
    setsfr(s, MDL, (u16)p); setsfr(s, MDH, p >> 16);
    setf(s, f, p >> 31, 0, sign ? (s32)p != (s16)p : p >> 16 != 0, p == 0, 0);
}
INL void op_div(ARGS, const int op) {
    u16 d = RW(N), q = 0, r = 0; int v = 0; u32 md = (u32)m16(s, MDH) << 16 | m16(s, MDL);
    if (!d) v = 1;
    else if (op == 0x4B) { s32 x = (s16)md, y = (s16)d; q = x / y; r = x % y; v = x / y == 32768; }
    else if (op == 0x5B) { q = (u16)md / d; r = (u16)md % d; }
    else if (op == 0x6B) { int64_t x = (s32)md, y = (s16)d, z = x / y; v = z != (s16)z; q = (u16)z; r = (u16)(x % y); }
    else { u32 z = md / d; v = z > 0xFFFF; q = z; r = md % d; }
    if (d) { setsfr(s, MDL, q); setsfr(s, MDH, r); }
    setf(s, f, q >> 15, 0, v, q == 0, 0);
}
INL void op_shr(ARGS, const int kind) { SW(N, shift(s, f, kind, RW(N), RW(M) & 15)); }              /* by a register */
INL void op_shi(ARGS, const int kind) { SW(M, shift(s, f, kind, RW(M), N)); }                       /* by a constant */
INL void op_prior(ARGS) { u16 v = RW(M); int z = v == 0; SW(N, z ? 0 : __builtin_clz(v) - 16); setf(s, f, 0, 0, 0, z, 0); }
INL void op_bit2(ARGS, const int op) {                     /* BMOV BMOVN BOR BAND BXOR BCMP: QQ.q is the source, ZZ.z the destination */
    int a = GETBIT(b1, b3 >> 4), d = GETBIT(b2, b3 & 15), r = 0;
    if (op == 0x4A || op == 0x3A) { r = op == 0x4A ? a : !a; SETBIT(b2, b3 & 15, r); setf(s, f, a, 0, 0, !a, 0); return; }
    if (op != 0x2A) { r = op == 0x5A ? a | d : op == 0x6A ? a & d : a ^ d; SETBIT(b2, b3 & 15, r); }
    setf(s, f, a ^ d, a & d, a | d, !(a | d), 0);
}
INL void op_cmpid(ARGS, const int hi, const int lo) {      /* CMPI1 CMPI2 CMPD1 CMPD2 */
    const int d = hi == 8 ? 1 : hi == 9 ? 2 : hi == 10 ? -1 : -2; u16 v = lo == 0 ? N : lo == 2 ? r16(s, f, phys(W)) : W, x = RW(M);
    sub(s, f, x, v, 0, 0, 1); SW(M, x + d);
}
INL void op_neg(ARGS) { SW(N, sub(s, f, 0, RW(N), 0, 0, 1)); }
INL void op_negb(ARGS) { SB(N, sub(s, f, 0, RB(N), 0, 0, 0)); }
INL void op_cpl(ARGS) { u16 v = RW(N), r = ~v; SW(N, r); setf(s, f, r >> 15, 0, 0, r == 0, v == 0x8000); }
INL void op_cplb(ARGS) { u8 v = RB(N), r = ~v; SB(N, r); setf(s, f, r >> 7, 0, 0, r == 0, v == 0x80); }
INL void op_84(ARGS) { u16 v = r16(s, f, phys(W)); pw16(s, f, phys(RW(M)), v); MOVF(v, 1); }
INL void op_A4(ARGS) { u8 v = r8(s, f, phys(W)); pw8(s, f, phys(RW(M)), v); MOVF(v, 0); }
INL void op_94(ARGS) { u16 v = pr16(s, f, phys(RW(M))); w16(s, f, phys(W), v); MOVF(v, 1); }
INL void op_B4(ARGS) { u8 v = pr8(s, f, phys(RW(M))); w8(s, f, phys(W), v); MOVF(v, 0); }
INL void op_88(ARGS) { u16 v = RW(N), p = RW(M) - 2; SW(M, p); pw16(s, f, phys(p), v); MOVF(v, 1); }
INL void op_89(ARGS) { u8 v = RB(N); u16 p = RW(M) - 1; SW(M, p); pw8(s, f, phys(p), v); MOVF(v, 0); }
INL void op_98(ARGS) { u16 p = RW(M), v = pr16(s, f, phys(p)); SW(M, p + 2); SW(N, v); MOVF(v, 1); }
INL void op_99(ARGS) { u16 p = RW(M); u8 v = pr8(s, f, phys(p)); SW(M, p + 1); SB(N, v); MOVF(v, 0); }
INL void op_A8(ARGS) { u16 v = pr16(s, f, phys(RW(M))); SW(N, v); MOVF(v, 1); }
INL void op_A9(ARGS) { u8 v = pr8(s, f, phys(RW(M))); SB(N, v); MOVF(v, 0); }
INL void op_B8(ARGS) { u16 v = RW(N); pw16(s, f, phys(RW(M)), v); MOVF(v, 1); }
INL void op_B9(ARGS) { u8 v = RB(N); pw8(s, f, phys(RW(M)), v); MOVF(v, 0); }
INL void op_mm16(ARGS, const int hi) {                     /* MOV [Rn],[Rm] with +, both ways */
    u16 p = RW(M), d = RW(N), v = pr16(s, f, phys(p)); pw16(s, f, phys(d), v);
    if (hi == 13) SW(N, d + 2);
    if (hi == 14) SW(M, p + 2);
    MOVF(v, 1);
}
INL void op_mm8(ARGS, const int hi) {
    u16 p = RW(M), d = RW(N); u8 v = pr8(s, f, phys(p)); pw8(s, f, phys(d), v);
    if (hi == 13) SW(N, d + 1);
    if (hi == 14) SW(M, p + 1);
    MOVF(v, 0);
}
INL void op_C4(ARGS) { u16 v = RW(N); pw16(s, f, phys(RW(M) + W), v); MOVF(v, 1); }
INL void op_D4(ARGS) { u16 v = pr16(s, f, phys(RW(M) + W)); SW(N, v); MOVF(v, 1); }
INL void op_E4(ARGS) { u8 v = RB(N); pw8(s, f, phys(RW(M) + W), v); MOVF(v, 0); }
INL void op_F4(ARGS) { u8 v = pr8(s, f, phys(RW(M) + W)); SB(N, v); MOVF(v, 0); }
#define ZEXT(v) setf(s, f, 0, FC, FV, (v) == 0, 0)
#define SEXT(v) setf(s, f, (v) >> 7, FC, FV, (v) == 0, 0)
INL void op_C0(ARGS) { u8 v = RB(N); SW(M, v); ZEXT(v); }
INL void op_D0(ARGS) { u8 v = RB(N); SW(M, (u16)(s8)v); SEXT(v); }
INL void op_C2(ARGS) { u8 v = r8(s, f, phys(W)); SETREGW(v); ZEXT(v); }
INL void op_D2(ARGS) { u8 v = r8(s, f, phys(W)); SETREGW((u16)(s8)v); SEXT(v); }
INL void op_C5(ARGS) { u8 v = GETREGB; w16(s, f, phys(W), v); ZEXT(v); }
INL void op_D5(ARGS) { u8 v = GETREGB; w16(s, f, phys(W), (u16)(s8)v); SEXT(v); }
INL void op_E0(ARGS) { SW(M, N); MOVF(N, 1); }
INL void op_E1(ARGS) { SB(M, N); MOVF(N, 0); }
INL void op_E6(ARGS) { SETREGW(W); MOVF(W, 1); }
INL void op_E7(ARGS) { SETREGB(b2); MOVF(b2, 0); }
INL void op_F0(ARGS) { u16 v = RW(M); SW(N, v); MOVF(v, 1); }
INL void op_F1(ARGS) { u8 v = RB(M); SB(N, v); MOVF(v, 0); }
INL void op_F2(ARGS) { u16 v = r16(s, f, phys(W)); SETREGW(v); MOVF(v, 1); }
INL void op_F3(ARGS) { u8 v = r8(s, f, phys(W)); SETREGB(v); MOVF(v, 0); }
INL void op_F6(ARGS) { u16 v = GETREGW; w16(s, f, phys(W), v); MOVF(v, 1); }
INL void op_F7(ARGS) { u8 v = GETREGB; w8(s, f, phys(W), v); MOVF(v, 0); }
INL void op_scxt(ARGS, const int op) { u16 v = op == 0xC6 ? W : r16(s, f, phys(W)); push(s, f, GETREGW); SETREGW(v); }
INL void op_EC(ARGS) { u16 v = GETREGW; push(s, f, v); MOVF(v, 1); }
INL void op_FC(ARGS) { u16 v = pop(s, f); SETREGW(v); MOVF(v, 1); }
INL void op_nop(ARGS) {}                                   /* NOP DISWDT SRVWDT EINIT ATOMIC */

/* X(opcode, call) for all of the above. translate.py reads this table, too (ROW8 and BITS it writes out itself). */
#define ROW8(X, h) X(0x##h##0, op_##h##0(PASS)) X(0x##h##1, op_##h##1(PASS)) X(0x##h##2, op_##h##2(PASS)) X(0x##h##3, op_##h##3(PASS)) X(0x##h##4, op_##h##4(PASS)) \
    X(0x##h##5, op_##h##5(PASS)) X(0x##h##6, op_##h##6(PASS)) X(0x##h##7, op_##h##7(PASS)) \
    X(0x##h##8, if (M & 8) op_##h##8p(PASS); else op_##h##8i(PASS)) X(0x##h##9, if (M & 8) op_##h##9p(PASS); else op_##h##9i(PASS))
#define BITS(X, h) X(0x##h##E, op_bclr(PASS, 0x##h)) X(0x##h##F, op_bset(PASS, 0x##h))
#define OPS(X) ROW8(X, 0) ROW8(X, 1) ROW8(X, 2) ROW8(X, 3) ROW8(X, 4) ROW8(X, 5) ROW8(X, 6) ROW8(X, 7) \
    BITS(X, 0) BITS(X, 1) BITS(X, 2) BITS(X, 3) BITS(X, 4) BITS(X, 5) BITS(X, 6) BITS(X, 7) BITS(X, 8) BITS(X, 9) BITS(X, A) BITS(X, B) BITS(X, C) BITS(X, D) BITS(X, E) BITS(X, F) \
    X(0x0A, op_bfld(PASS, 0)) X(0x1A, op_bfld(PASS, 1)) X(0x0B, op_mul(PASS, 1)) X(0x1B, op_mul(PASS, 0)) \
    X(0x4B, op_div(PASS, 0x4B)) X(0x5B, op_div(PASS, 0x5B)) X(0x6B, op_div(PASS, 0x6B)) X(0x7B, op_div(PASS, 0x7B)) \
    X(0x0C, op_shr(PASS, 0)) X(0x1C, op_shi(PASS, 0)) X(0x2C, op_shr(PASS, 1)) X(0x3C, op_shi(PASS, 1)) X(0x4C, op_shr(PASS, 2)) X(0x5C, op_shi(PASS, 2)) \
    X(0x6C, op_shr(PASS, 3)) X(0x7C, op_shi(PASS, 3)) X(0xAC, op_shr(PASS, 4)) X(0xBC, op_shi(PASS, 4)) X(0x2B, op_prior(PASS)) \
    X(0x2A, op_bit2(PASS, 0x2A)) X(0x3A, op_bit2(PASS, 0x3A)) X(0x4A, op_bit2(PASS, 0x4A)) X(0x5A, op_bit2(PASS, 0x5A)) X(0x6A, op_bit2(PASS, 0x6A)) X(0x7A, op_bit2(PASS, 0x7A)) \
    X(0x80, op_cmpid(PASS, 8, 0)) X(0x90, op_cmpid(PASS, 9, 0)) X(0xA0, op_cmpid(PASS, 10, 0)) X(0xB0, op_cmpid(PASS, 11, 0)) \
    X(0x82, op_cmpid(PASS, 8, 2)) X(0x92, op_cmpid(PASS, 9, 2)) X(0xA2, op_cmpid(PASS, 10, 2)) X(0xB2, op_cmpid(PASS, 11, 2)) \
    X(0x86, op_cmpid(PASS, 8, 6)) X(0x96, op_cmpid(PASS, 9, 6)) X(0xA6, op_cmpid(PASS, 10, 6)) X(0xB6, op_cmpid(PASS, 11, 6)) \
    X(0x81, op_neg(PASS)) X(0xA1, op_negb(PASS)) X(0x91, op_cpl(PASS)) X(0xB1, op_cplb(PASS)) \
    X(0x84, op_84(PASS)) X(0xA4, op_A4(PASS)) X(0x94, op_94(PASS)) X(0xB4, op_B4(PASS)) X(0x88, op_88(PASS)) X(0x89, op_89(PASS)) X(0x98, op_98(PASS)) X(0x99, op_99(PASS)) \
    X(0xA8, op_A8(PASS)) X(0xA9, op_A9(PASS)) X(0xB8, op_B8(PASS)) X(0xB9, op_B9(PASS)) \
    X(0xC8, op_mm16(PASS, 12)) X(0xD8, op_mm16(PASS, 13)) X(0xE8, op_mm16(PASS, 14)) X(0xC9, op_mm8(PASS, 12)) X(0xD9, op_mm8(PASS, 13)) X(0xE9, op_mm8(PASS, 14)) \
    X(0xC4, op_C4(PASS)) X(0xD4, op_D4(PASS)) X(0xE4, op_E4(PASS)) X(0xF4, op_F4(PASS)) X(0xC0, op_C0(PASS)) X(0xD0, op_D0(PASS)) X(0xC2, op_C2(PASS)) X(0xD2, op_D2(PASS)) \
    X(0xC5, op_C5(PASS)) X(0xD5, op_D5(PASS)) X(0xE0, op_E0(PASS)) X(0xE1, op_E1(PASS)) X(0xE6, op_E6(PASS)) X(0xE7, op_E7(PASS)) X(0xF0, op_F0(PASS)) X(0xF1, op_F1(PASS)) \
    X(0xF2, op_F2(PASS)) X(0xF3, op_F3(PASS)) X(0xF6, op_F6(PASS)) X(0xF7, op_F7(PASS)) X(0xC6, op_scxt(PASS, 0xC6)) X(0xD6, op_scxt(PASS, 0xD6)) X(0xEC, op_EC(PASS)) X(0xFC, op_FC(PASS)) \
    X(0xCC, op_nop(PASS)) X(0xA5, op_nop(PASS)) X(0xA7, op_nop(PASS)) X(0xB5, op_nop(PASS))
