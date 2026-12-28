// can_flag_fd36_67 @ 0aff44  (26 bytes)

/* Decides which CAN signals may be used: 0xFD36.6 = gear state from the gearbox module, only if one
   is fitted (0xFD36.15) and 0x704E2 is not 0; 0xFD36.7 = road speed from the ABS (0xD160), if
   0x704E4 is not 0 (0aff44). Both stock 1. Runs with the gearbox type set-up 0d3e98. On this manual
   car only 0xFD36.7 is active */

void can_flag_fd36_67(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = v_can_flags & 0xff3f;
  uVar2 = v_can_flags & 0x8000;
  v_can_flags = uVar1;
  if (uVar2 != 0) {
    v_can_flags = uVar1 | ((PSW & 8) >> 3 ^ 1) << 6;
  }
  v_can_flags = v_can_flags | ((PSW & 8) >> 3 ^ 1) << 7;
  return;
}


/* ---- disassembly ----
0aff44  bclr 0xfd36.0x7
0aff46  bclr 0xfd36.0x6
0aff48  jnb 0xfd36.0xf,0x0aff54
0aff4c  movb RL1,0x4e2
0aff50  bmovn 0xfd36.0x6,0xff10.0x3
0aff54  LAB_0aff54: movb RL1,0x4e4
0aff58  bmovn 0xfd36.0x7,0xff10.0x3
0aff5c  rets
*/
