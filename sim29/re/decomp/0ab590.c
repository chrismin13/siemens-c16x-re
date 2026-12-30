// odo_boot_init @ 0ab590  (44 bytes)

/* Boot init (0dd90c): zeroes triplicated rolling distance 0xE7A6..A8 and trip distance 0xCA3C:3E,
   latches baseline 0xCA4C:4E = NVM odometer 0xC2B8:BA */

void odo_boot_init(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  sys_triple8_write(0xe7a6,0xe7a7,0xe7a8,0);
  v_odo_trip_lo = 0;
  v_odo_trip_hi = 0;
  uVar1 = v_odo_total_lo;
  uVar2 = v_odo_total_hi;
  v_odo_keyon_lo = uVar1;
  v_odo_keyon_hi = uVar2;
  return;
}


/* ---- disassembly ----
0ab590  mov r12,#0xe7a6
0ab594  mov r13,#0xe7a7
0ab598  mov r14,#0xe7a8
0ab59c  mov r15,#0x0
0ab59e  calls 0x09aab2
0ab5a2  mov 0xca3c,0xff1c
0ab5a6  mov 0xca3e,0xff1c
0ab5aa  mov r4,0xc2b8
0ab5ae  mov r5,0xc2ba
0ab5b2  mov 0xca4c,r4
0ab5b6  mov 0xca4e,r5
0ab5ba  rets
*/
