// can_tx_1a0 @ 0b07a2  (60 bytes)

/* builder id 0x1A0 (50 ms, 4 B): b0 0, b1-2 idle target 0xE16A*4, b3 0xE190>>3 */

void can_tx_1a0(void)

{
  ushort uVar1;
  
  DAT_00fdb2 = 0;
  v_can_tx_buf = 0;
  DAT_00d125 = (char)(v_idle_target >> 6);
  DAT_00d126 = (char)(v_idle_target << 2);
  uVar1 = DAT_00e190 >> 3;
  if (0xff < uVar1) {
    uVar1 = 0xff;
  }
  DAT_00d127 = (char)uVar1;
  return;
}


/* ---- disassembly ----
0b07a2  mov 0xfdb2,0xff1c
0b07a6  movb RL1,0xfdb2
0b07aa  movb 0xd124,RL1
0b07ae  mov r12,0xe16a
0b07b2  shr r12,#0x6
0b07b4  mov r2,r12
0b07b6  movb 0xd125,RL2
0b07ba  mov r12,0xe16a
0b07be  shl r12,#0x2
0b07c0  mov r3,r12
0b07c2  movb 0xd126,RL3
0b07c6  mov r12,0xe190
0b07ca  shr r12,#0x3
0b07cc  cmp r12,#0xff
0b07d0  jmpr cc_ULE,0x0b07d6
0b07d2  mov r12,#0xff
0b07d6  LAB_0b07d6: mov r1,r12
0b07d8  movb 0xd127,RL1
0b07dc  rets
*/
