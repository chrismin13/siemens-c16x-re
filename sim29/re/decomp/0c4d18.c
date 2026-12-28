// FUN_0c4d18 @ 0c4d18  (20 bytes)

void FUN_0c4d18(void)

{
  ushort uVar1;
  
  DAT_00d024 = 0x400;
  DAT_00d022 = 0x400;
  uVar1 = DAT_00d02a;
  DAT_00d02a = uVar1 | 1;
  return;
}


/* ---- disassembly ----
0c4d18  mov r4,#0x400
0c4d1c  mov 0xd024,r4
0c4d20  mov 0xd022,r4
0c4d24  mov r5,#0x1
0c4d26  or 0xd02a,r5
0c4d2a  rets
*/
