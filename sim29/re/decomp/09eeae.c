// FUN_09eeae @ 09eeae  (62 bytes)

void FUN_09eeae(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00c294;
  if (uVar1 < 0x203) {
    DAT_00e02f = 0;
    return;
  }
  uVar1 = DAT_00c294;
  if (uVar1 < (ushort)&UNK_00c140) {
    uVar1 = DAT_00c294;
    DAT_00e02f = (char)(uVar1 / 0xc1) + -2;
    return;
  }
  DAT_00e02f = 0xfe;
  return;
}


/* ---- disassembly ----
09eeae  mov r4,0xc294
09eeb2  cmp r4,#0x202
09eeb6  jmpr cc_UGT,0x09eebe
09eeb8  movb 0xe02f,0xff1c
09eebc  rets
09eebe  LAB_09eebe: mov r4,0xc294
09eec2  cmp r4,#0xc140
09eec6  jmpr cc_C,0x09eed2
09eec8  movb RL4,#0xfe
09eecc  movb 0xe02f,RL4
09eed0  rets
09eed2  LAB_09eed2: mov r4,0xc294
09eed6  mov r5,#0xc1
09eeda  mov 0xfe0e,r4
09eede  divu r5
09eee0  mov r4,0xfe0e
09eee4  sub r4,#0x2
09eee6  movb 0xe02f,RL4
09eeea  rets
*/
