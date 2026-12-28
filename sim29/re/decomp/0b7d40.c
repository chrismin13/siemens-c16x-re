// FUN_0b7d40 @ 0b7d40  (140 bytes)

void FUN_0b7d40(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  
  uVar6 = DAT_00fdaa;
  if (((uVar6 & 0x4000) == 0) || (uVar6 = DAT_00fd30, (uVar6 & 0x8000) != 0)) {
    uVar6 = DAT_00fd3e;
    DAT_00fd3e = uVar6 | 0x80;
    DAT_00e192 = 0;
  }
  else {
    bVar1 = DAT_00e2d7;
    if (DAT_001d62 < bVar1) {
      uVar6 = DAT_00fd3e;
      DAT_00fd3e = uVar6 & 0xff7f;
      DAT_00e192 = 0xf;
    }
    else {
      uVar6 = DAT_00fd3e;
      DAT_00fd3e = uVar6 | 0x80;
      DAT_00e192 = 0;
    }
  }
  uVar6 = DAT_00fd78;
  if ((uVar6 & 0x40) == 0) {
    DAT_00e190 = 0;
  }
  else {
    DAT_00e190 = 0xf;
  }
  uVar6 = DAT_00fdfe;
  if ((uVar6 & 0x10) == 0) {
    DAT_00e18f = 0;
  }
  else {
    DAT_00e18f = 0xf;
  }
  uVar6 = DAT_00fdf6;
  uVar7 = DAT_00fdf6;
  uVar8 = DAT_00fdf6;
  uVar9 = DAT_00fdf6;
  DAT_00e191 = (byte)((uVar7 & 0x20) >> 5) | (byte)(((uVar6 & 0x100) >> 8) << 1) |
               (byte)(((uVar8 & 0x20) >> 5) << 2) | (byte)(((uVar9 & 0x100) >> 8) << 3);
  bVar4 = DAT_00e192;
  bVar2 = DAT_00e190;
  bVar1 = DAT_00e18f;
  bVar3 = DAT_00e191;
  bVar5 = DAT_00f6ca._0_1_;
  DAT_00e18e = bVar4 | bVar2 | bVar1 | bVar3 | bVar5;
  return;
}


/* ---- disassembly ----
0b7d40  jnb 0xfdaa.0xe,0x0b7d64
0b7d44  jb 0xfd30.0xf,0x0b7d64
0b7d48  movb RL4,0xe2d7
0b7d4c  cmpb RL4,0x1d62
0b7d50  jmpr cc_ULE,0x0b7d5c
0b7d52  bclr 0xfd3e.0x7
0b7d54  movb RL5,#0xf
0b7d56  movb 0xe192,RL5
0b7d5a  jmpr cc_UC,0x0b7d6a
0b7d5c  LAB_0b7d5c: bset 0xfd3e.0x7
0b7d5e  movb 0xe192,0xff1c
0b7d62  jmpr cc_UC,0x0b7d6a
0b7d64  LAB_0b7d64: bset 0xfd3e.0x7
0b7d66  movb 0xe192,0xff1c
0b7d6a  LAB_0b7d6a: jnb 0xfd78.0x6,0x0b7d76
0b7d6e  movb RL4,#0xf
0b7d70  movb 0xe190,RL4
0b7d74  jmpr cc_UC,0x0b7d7a
0b7d76  LAB_0b7d76: movb 0xe190,0xff1c
0b7d7a  LAB_0b7d7a: jb 0xfdfe.0x4,0x0b7d84
0b7d7e  movb 0xe18f,0xff1c
0b7d82  jmpr cc_UC,0x0b7d8a
0b7d84  LAB_0b7d84: movb RL4,#0xf
0b7d86  movb 0xe18f,RL4
0b7d8a  LAB_0b7d8a: mov r4,#0x0
0b7d8c  bmov r4.0x0,0xfdf6.0x8
0b7d90  shl r4,#0x1
0b7d92  movb RL5,#0x0
0b7d94  bmov r5.0x0,0xfdf6.0x5
0b7d98  orb RL5,RL4
0b7d9a  mov r4,#0x0
0b7d9c  bmov r4.0x0,0xfdf6.0x5
0b7da0  shl r4,#0x2
0b7da2  orb RL5,RL4
0b7da4  mov r4,#0x0
0b7da6  bmov r4.0x0,0xfdf6.0x8
0b7daa  shl r4,#0x3
0b7dac  orb RL5,RL4
0b7dae  movb 0xe191,RL5
0b7db2  movb RL4,0xe192
0b7db6  orb RL4,0xe190
0b7dba  orb RL4,0xe18f
0b7dbe  orb RL4,0xe191
0b7dc2  orb RL4,0xf6ca
0b7dc6  movb 0xe18e,RL4
0b7dca  rets
*/
