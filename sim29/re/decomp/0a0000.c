// FUN_0a0000 @ 0a0000  (8 bytes)

void FUN_0a0000(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd1c;
  DAT_00fd1c = uVar1 & 0xf7ff;
  DAT_00e063 = 0xff;
  return;
}


/* ---- disassembly ----
0a0000  bclr 0xfd1c.0xb
0a0002  movb 0xe063,0xff1e
0a0006  rets
*/
