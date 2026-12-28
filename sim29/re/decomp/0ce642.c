// FUN_0ce642 @ 0ce642  (32 bytes)

void FUN_0ce642(void)

{
  ushort uVar1;
  
  DAT_00e2d3 = 0;
  DAT_00d1ec = 0;
  DAT_00d1ea = 0;
  DAT_00d1e8 = 0;
  DAT_00d1e6 = 0;
  FUN_0ae63c(0x74);
  uVar1 = DAT_00fd5c;
  DAT_00fd5c = uVar1 & 0x7fff;
  return;
}


/* ---- disassembly ----
0ce642  movb 0xe2d3,0xff1c
0ce646  mov 0xd1ec,0xff1c
0ce64a  mov 0xd1ea,0xff1c
0ce64e  mov 0xd1e8,0xff1c
0ce652  mov 0xd1e6,0xff1c
0ce656  mov r12,#0x74
0ce65a  calls 0x0ae63c
0ce65e  bclr 0xfd5c.0xf
0ce660  rets
*/
