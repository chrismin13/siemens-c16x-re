// odo_kl15_init @ 0ab548  (52 bytes)

/* KL15-on init (0ddb62): resets triplicated rolling distance 0xE7A6..A8=0 (via 09aab2), clears
   0xCA3C..42, latches key-on odometer baseline 0xCA4C:4E = NVM 0xC2B8:BA */

void odo_kl15_init(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  sys_triple8_write(0xe7a6,0xe7a7,0xe7a8,0);
  Ram00ca42 = 0;
  DAT_00ca40 = 0;
  v_odo_trip_lo = 0;
  v_odo_trip_hi = 0;
  uVar1 = v_odo_total_lo;
  uVar2 = v_odo_total_hi;
  v_odo_keyon_lo = uVar1;
  v_odo_keyon_hi = uVar2;
  return;
}


/* ---- disassembly ----
0ab548  mov r12,#0xe7a6
0ab54c  mov r13,#0xe7a7
0ab550  mov r14,#0xe7a8
0ab554  mov r15,#0x0
0ab556  calls 0x09aab2
0ab55a  mov 0xca42,0xff1c
0ab55e  mov 0xca40,0xff1c
0ab562  mov 0xca3c,0xff1c
0ab566  mov 0xca3e,0xff1c
0ab56a  mov r4,0xc2b8
0ab56e  mov r5,0xc2ba
0ab572  mov 0xca4c,r4
0ab576  mov 0xca4e,r5
0ab57a  rets
*/
