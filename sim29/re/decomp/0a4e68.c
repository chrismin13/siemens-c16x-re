// FUN_0a4e68 @ 0a4e68  (20 bytes)

void FUN_0a4e68(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xf7ff;
  DAT_00c934 = 0x10;
  FUN_0e4200((short)&DAT_00c934);
  return;
}


/* ---- disassembly ----
0a4e68  bclr 0xfd22.0xb
0a4e6a  movb RL4,#0x10
0a4e6e  movb 0xc934,RL4
0a4e72  mov r12,#0xc934
0a4e76  calls 0x0e4200
0a4e7a  rets
*/
