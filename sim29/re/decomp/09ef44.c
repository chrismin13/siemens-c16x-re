// FUN_09ef44 @ 09ef44  (4 bytes)

void FUN_09ef44(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd1c;
  DAT_00fd1c = uVar1 | 2;
  return;
}


/* ---- disassembly ----
09ef44  bset 0xfd1c.0x1
09ef46  rets
*/
