// FUN_0c644e @ 0c644e  (8 bytes)

void FUN_0c644e(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdb0;
  DAT_00fdb0 = uVar1 & 0xfffe;
  DAT_00cede = 0;
  return;
}


/* ---- disassembly ----
0c644e  bclr 0xfdb0.0x0
0c6450  mov 0xcede,0xff1c
0c6454  rets
*/
