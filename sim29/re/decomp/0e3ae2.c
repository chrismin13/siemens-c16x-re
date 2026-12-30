// can2_msgstate_clear @ 0e3ae2  (26 bytes)

/* Clears CAN2 5 message states 0xE3FB[5] and v_can2_drv_state 0xE54A=0 (S75 09bf4e) */

void can2_msgstate_clear(void)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    (&DAT_00e3fb)[bVar1] = 0;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 5);
  v_can2_drv_state = 0;
  return;
}


/* ---- disassembly ----
0e3ae2  mov [-r0],r6
0e3ae4  movb RL6,#0x0
0e3ae6  LAB_0e3ae6: movb RL4,#0x0
0e3ae8  movbz r5,RL6
0e3aea  movb [r5+#0xe3fb],RL4
0e3aee  addb RL6,#0x1
0e3af0  cmpb RL6,#0x5
0e3af2  jmpr cc_C,0x0e3ae6
0e3af4  mov 0xe54a,0xff1c
0e3af8  mov r6,[r0+]
0e3afa  rets
*/
