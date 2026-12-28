// FUN_0a037a @ 0a037a  (28 bytes)

void FUN_0a037a(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = DAT_00e38a;
  if ((bVar1 & 1) != 0) {
    uVar2 = DAT_00fdf4;
    DAT_00fdf4 = uVar2 & 0xfff7;
    return;
  }
  bVar1 = DAT_00e38a;
  if ((bVar1 & 2) != 0) {
    uVar2 = DAT_00fdf4;
    DAT_00fdf4 = uVar2 | 8;
  }
  return;
}


/* ---- disassembly ----
0a037a  movbz r4,0xe38a
0a037e  and r4,#0x1
0a0380  cmp r4,#0x0
0a0382  jmpr cc_EQ,0x0a0388
0a0384  bclr 0xfdf4.0x3
0a0386  rets
0a0388  LAB_0a0388: movbz r4,0xe38a
0a038c  and r4,#0x2
0a038e  cmp r4,#0x0
0a0390  jmpr cc_EQ,0x0a0394
0a0392  bset 0xfdf4.0x3
0a0394  LAB_0a0394: rets
*/
