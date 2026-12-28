// FUN_09c1cc @ 09c1cc  (12 bytes)

void FUN_09c1cc(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xffbf;
  uVar1 = DAT_00fd9c;
  DAT_00fd9c = uVar1 & 0xff7f;
  uVar1 = DAT_00fd9c;
  if ((uVar1 & 0x40) == 0) {
    uVar1 = DAT_00fdc4;
    DAT_00fdc4 = uVar1 & 0xfdff;
  }
  return;
}


/* ---- disassembly ----
09c1cc  bclr 0xfd12.0x6
09c1ce  bclr 0xfd9c.0x7
09c1d0  jb 0xfd9c.0x6,0x09c1d6
09c1d4  bclr 0xfdc4.0x9
09c1d6  LAB_09c1d6: rets
*/
