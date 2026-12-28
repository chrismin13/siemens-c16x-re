// FUN_09595c @ 09595c  (34 bytes)

void FUN_09595c(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd5c;
  DAT_00fd5c = uVar2 & 0xfff7;
  uVar2 = DAT_00fdee;
  DAT_00fdee = uVar2 | 0x8000;
  uVar2 = DAT_00fd5c;
  if ((uVar2 & 8) != 0) {
    uVar2 = DAT_00fd9a;
    DAT_00fd9a = uVar2 | 0x80;
    uVar2 = DAT_00fdf0;
    DAT_00fdf0 = uVar2 & 0xbfff;
  }
  DAT_00e2cc = 0;
  DAT_00e2cd = 0xff;
  cVar1 = DAT_00e2cc;
  if (cVar1 != '\0') {
    uVar2 = DAT_00fd9a;
    DAT_00fd9a = uVar2 | 0x80;
    uVar2 = DAT_00fdf0;
    DAT_00fdf0 = uVar2 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
09595c  bclr 0xfd5c.0x3
09595e  bset 0xfdee.0xf
095960  jnb 0xfd5c.0x3,0x095968
095964  bset 0xfd9a.0x7
095966  bclr 0xfdf0.0xe
095968  LAB_095968: movb 0xe2cc,0xff1c
09596c  movb 0xe2cd,0xff1e
095970  movb RL4,0xe2cc
095974  cmpb RL4,#0x0
095976  jmpr cc_EQ,0x09597c
095978  bset 0xfd9a.0x7
09597a  bclr 0xfdf0.0xe
09597c  LAB_09597c: rets
*/
