// FUN_09619a @ 09619a  (22 bytes)

void FUN_09619a(void)

{
  char cVar1;
  ushort uVar2;
  
  DAT_00e350 = 0;
  DAT_00e351 = 0xff;
  cVar1 = DAT_00e350;
  if (cVar1 != '\0') {
    uVar2 = DAT_00fd9a;
    DAT_00fd9a = uVar2 | 0x80;
    uVar2 = DAT_00fdf0;
    DAT_00fdf0 = uVar2 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
09619a  movb 0xe350,0xff1c
09619e  movb 0xe351,0xff1e
0961a2  movb RL4,0xe350
0961a6  cmpb RL4,#0x0
0961a8  jmpr cc_EQ,0x0961ae
0961aa  bset 0xfd9a.0x7
0961ac  bclr 0xfdf0.0xe
0961ae  LAB_0961ae: rets
*/
