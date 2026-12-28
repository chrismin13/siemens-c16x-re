// FUN_09d690 @ 09d690  (6 bytes)

void FUN_09d690(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xfffb;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xfffd;
  return;
}


/* ---- disassembly ----
09d690  bclr 0xfd18.0x2
09d692  bclr 0xfd18.0x1
09d694  rets
*/
