// FUN_09cc08 @ 09cc08  (10 bytes)

void FUN_09cc08(void)

{
  ushort uVar1;
  
  DAT_00f7d6 = 1;
  uVar1 = DAT_00fd16;
  DAT_00fd16 = uVar1 | 8;
  return;
}


/* ---- disassembly ----
09cc08  mov r4,#0x1
09cc0a  mov 0xf7d6,r4
09cc0e  bset 0xfd16.0x3
09cc10  rets
*/
