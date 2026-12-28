// FUN_09d748 @ 09d748  (8 bytes)

void FUN_09d748(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xefff;
  return;
}


/* ---- disassembly ----
09d748  bclr 0xfdf2.0x0
09d74a  bclr 0xfd18.0xb
09d74c  bclr 0xfd18.0xc
09d74e  rets
*/
