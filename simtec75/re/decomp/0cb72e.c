// obd_scale_trim_unused @ 0cb72e  (12 bytes)

/* [unused] No caller and no pointer in the program. Turns a signed fuel trim into an OBD byte with
   128 = no correction: (X/2+32768)/256; the used twin is 0cdcea */

ushort obd_scale_trim_unused(short param_1)

{
  return (param_1 >> 1) + 0x8000U >> 8;
}


/* ---- disassembly ----
0cb72e  ashr r12,#0x1
0cb730  add r12,#0x8000
0cb734  shr r12,#0x8
0cb736  mov r4,r12
0cb738  rets
*/
