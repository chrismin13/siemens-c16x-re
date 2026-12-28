// obd_trim_pct_encode @ 0cdcea  (12 bytes)

/* Mode 01 PID 06/07 encoder: ((s16 x >> 1) + 0x8000) >> 8 (0x80 = 0 %, 1 LSB = 100/128 = 0.78125 %,
   +7864 -> +11.72 %, -7864 -> -12.50 %) */

ushort obd_trim_pct_encode(short param_1)

{
  return (param_1 >> 1) + 0x8000U >> 8;
}


/* ---- disassembly ----
0cdcea  ashr r12,#0x1
0cdcec  add r12,#0x8000
0cdcf0  shr r12,#0x8
0cdcf2  mov r4,r12
0cdcf4  rets
*/
