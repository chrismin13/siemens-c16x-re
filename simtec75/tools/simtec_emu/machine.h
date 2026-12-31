/* The state of one simulated CPU, shared by the interpreter (c166.c), the translated program (translate.py) and the engine loop (plant.c).
 * cpu.py has the same structure in ctypes. */
#ifndef MACHINE_H
#define MACHINE_H
#include <stdint.h>

typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int8_t s8; typedef int16_t s16; typedef int32_t s32; typedef int64_t s64;
#define MEM 0x100000
enum { DPP = 0xFE00, CSP = 0xFE08, MDH = 0xFE0C, MDL = 0xFE0E, CPR = 0xFE10, SPR = 0xFE12, PSW = 0xFF10, ROM_START = 0x70000 };
enum { DPP0 = 0x1C, DPP1 = 0x1D, DPP2 = 0x24, DPP3 = 3, CP0 = 0xF290 };                          /* as cpu.py sets them, never changed by the tasks */
enum { OK = 0, BAD_OPCODE = 1, LIMIT = 2, ROM_WRITE = 3, TRAPPED = 4, ODD_WORD = 5, SFR_PTR = 6 };
enum { DONE = 0, HAND_OVER = 1, FAULT = 2, ELSEWHERE = 3 };
/* How a translated function ends: returned; stopped at s->pc, the interpreter has to finish it; error; all translated callers have to stop, too, and the
 * outermost loop goes on at s->pc (DPP0 still changed, or not returned to the caller). */
#define FUNCTIONS 4096

typedef struct {
    u8 mem[MEM];
    u8 seen[MEM];           /* only while track is set: bit 0 written, bit 1 read before write, bit 2 pc executed, bit 3 branch taken, bit 4 branch not taken */
    u8 changed[FUNCTIONS];  /* translated functions whose code in mem differs from the program they were made from: interpreted instead */
    u64 count;              /* instructions so far */
    u64 stop_count, soft_count;     /* error beyond the first; beyond the second only the interpreter runs, so that the error comes at the right instruction */
    u32 fault_pc, error;
    s32 track, interpret;   /* set by the caller: keep seen; never use the translated program */
    u32 pc;                 /* 24-bit address of the next instruction */
    s32 ext_n, ext_kind, extr_n; u32 ext_base;
} S;

typedef int (*translated)(S *);
typedef struct { u32 entry, ranges, n; } entry_t;                                               /* n code ranges from index `ranges` on */

#define API __attribute__((visibility("default")))                                             /* called from Python; all else stays inside the library */
API int run(S *s, u32 addr, int near, u32 limit);
int until(S *s, u32 stop, u16 sp);
#endif
