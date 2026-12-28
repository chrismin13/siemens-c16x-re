// FUN_09ff80 @ 09ff80  (22 bytes)

void FUN_09ff80(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fdaa;
  if ((((uVar2 & 0x4000) != 0) && (uVar2 = DAT_00fdf2, (uVar2 & 1) != 0)) && (DAT_002225 == '\x01'))
  {
    uVar1 = DAT_00fd22;
    uVar3 = DAT_00fd86;
    uVar2 = DAT_00fd22;
    DAT_00fd22 = uVar2 & 0xfffb | ((uVar3 & 0x1000) >> 0xc) << 2;
  }
  return;
}


/* ---- disassembly ----
09ff80  jnb 0xfdaa.0xe,0x09ff94
09ff84  jnb 0xfdf2.0x0,0x09ff94
09ff88  movb RL4,0x2225
09ff8c  cmpb RL4,#0x1
09ff8e  jmpr cc_NE,0x09ff94
09ff90  bmov 0xfd22.0x2,0xfd86.0xc
09ff94  LAB_09ff94: rets
*/
