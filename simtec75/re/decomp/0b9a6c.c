// diag_ae_cpida2 @ 0b9a6c  (78 bytes)

/* Tester $AE A2: heats the electric thermostat with duty value/256 (D360, FD4A.4, output D1C0 in
   0b5c28), any engine state, so the engine may run cooler than normal. Ends on give back, AE 00 or
   5 s without the tester. With heater fault FDAA.8 the fixed 70 % wins. Stores nothing */

void diag_ae_cpida2(void)

{
  v_diag_ign_flags = v_diag_ign_flags & 0xffef;
  (&DAT_00c8ea)[*(byte *)((uint3)((ushort)DAT_00c739 * 10) + 0x91798)] = DAT_00c73a;
  if (DAT_00c736 == '\a') {
    v_diag_ign_flags = v_diag_ign_flags | 0x10;
    DAT_00d360 = (ushort)DAT_00c73a << 8;
    return;
  }
  if (DAT_00c736 != '\0') {
    v_diag_nrc = 0x31;
    diag_devctl_stop_all();
    return;
  }
  v_diag_ign_flags = v_diag_ign_flags & 0xffef;
  DAT_00d360 = 0;
  return;
}


/* ---- disassembly ----
0b9a6c  bclr 0xfd4a.0x4
0b9a6e  movb RL1,0xc73a
0b9a72  movbz r12,0xc739
0b9a76  mov r13,r12
0b9a78  shl r13,#0x2
0b9a7a  add r13,r12
0b9a7c  shl r13,#0x1
0b9a7e  movb RL2,[r13+#0x9798]
0b9a82  movbz r12,RL2
0b9a84  movb [r12+#0xc8ea],RL1
0b9a88  movb RL1,0xc736
0b9a8c  cmpb RL1,#0x7
0b9a8e  jmpr cc_NE,0x0b9a9e
0b9a90  bset 0xfd4a.0x4
0b9a92  movbz r12,0xc73a
0b9a96  shl r12,#0x8
0b9a98  mov 0xd360,r12
0b9a9c  rets
0b9a9e  LAB_0b9a9e: movb RL1,0xc736
0b9aa2  jmpr cc_NE,0x0b9aac
0b9aa4  bclr 0xfd4a.0x4
0b9aa6  mov 0xd360,0xff1c
0b9aaa  rets
0b9aac  LAB_0b9aac: movb RL1,#0x31
0b9ab0  movb 0xf435,RL1
0b9ab4  calls 0x0b908a
0b9ab8  rets
*/
