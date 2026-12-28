// FUN_09609a @ 09609a  (52 bytes)

void FUN_09609a(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  
  bVar3 = DAT_00e30e;
  DAT_00e305 = bVar3;
  DAT_00e307 = ~bVar3;
  bVar1 = DAT_00e305;
  if (bVar3 != bVar1) {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  DAT_00e306 = 0;
  DAT_00e308 = 0xff;
  cVar2 = DAT_00e306;
  if (cVar2 != '\0') {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
09609a  mov [-r0],r6
09609c  movb RL6,0xe30e
0960a0  movb 0xe305,RL6
0960a4  movb RL4,RL6
0960a6  cplb RL4
0960a8  movb 0xe307,RL4
0960ac  cmpb RL6,0xe305
0960b0  jmpr cc_EQ,0x0960b6
0960b2  bset 0xfd9a.0x7
0960b4  bclr 0xfdf0.0xe
0960b6  LAB_0960b6: movb 0xe306,0xff1c
0960ba  movb 0xe308,0xff1e
0960be  movb RL4,0xe306
0960c2  cmpb RL4,#0x0
0960c4  jmpr cc_EQ,0x0960ca
0960c6  bset 0xfd9a.0x7
0960c8  bclr 0xfdf0.0xe
0960ca  LAB_0960ca: mov r6,[r0+]
0960cc  rets
*/
