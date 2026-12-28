// FUN_0e61ba @ 0e61ba  (28 bytes)

void FUN_0e61ba(void)

{
  ushort uVar1;
  
  DAT_00fb4a = 0x1000;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 & 0xfffe;
  uVar1 = DAT_00fdaa;
  DAT_00fdaa = uVar1 & 0xff7f;
  uVar1 = DAT_00fdaa;
  DAT_00fdaa = uVar1 & 0xffbf;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 0x100;
  __atomic(2);
  uVar1 = DAT_00fd98;
  if ((uVar1 & 0x800) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 & 0xff3f | 0xc0;
  }
  return;
}


/* ---- disassembly ----
0e61ba  mov r4,#0x1000
0e61be  mov 0xfb4a,r4
0e61c2  bclr 0xfdbc.0x0
0e61c4  bclr 0xfdaa.0x7
0e61c6  bclr 0xfdaa.0x6
0e61c8  bset 0xfdbc.0x8
0e61ca  atomic #0x2
0e61cc  jb 0xfd98.0xb,0x0e61d4
0e61d0  bfldl 0xff72,#0xc0,#0xc0
0e61d4  LAB_0e61d4: rets
*/
