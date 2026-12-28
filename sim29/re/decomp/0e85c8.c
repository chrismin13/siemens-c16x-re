// FUN_0e85c8 @ 0e85c8  (16 bytes)

void FUN_0e85c8(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 & 0xfff7;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 0x800;
  __atomic(2);
  uVar1 = DAT_00fd98;
  if ((uVar1 & 0x800) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 & 0xff3f | 0xc0;
  }
  return;
}


/* ---- disassembly ----
0e85c8  bclr 0xfdbc.0x3
0e85ca  bset 0xfdbc.0xb
0e85cc  atomic #0x2
0e85ce  jb 0xfd98.0xb,0x0e85d6
0e85d2  bfldl 0xff72,#0xc0,#0xc0
0e85d6  LAB_0e85d6: rets
*/
