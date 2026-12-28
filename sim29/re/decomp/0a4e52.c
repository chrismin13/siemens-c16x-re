// FUN_0a4e52 @ 0a4e52  (22 bytes)

void FUN_0a4e52(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 | 0x800;
  DAT_00c934 = 0xf;
  FUN_0e4200((short)&DAT_00c934);
  FUN_0a69de();
  return;
}


/* ---- disassembly ----
0a4e52  bset 0xfd22.0xb
0a4e54  movb RL4,#0xf
0a4e56  movb 0xc934,RL4
0a4e5a  mov r12,#0xc934
0a4e5e  calls 0x0e4200
0a4e62  calls 0x0a69de
0a4e66  rets
*/
