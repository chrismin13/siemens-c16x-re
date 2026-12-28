// FUN_0e57b0 @ 0e57b0  (16 bytes)

void FUN_0e57b0(void)

{
  ushort uVar1;
  
  FUN_0e57c0();
  CC7IC = 7;
  uVar1 = CC7IC;
  CC7IC = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0e57b0  calls 0x0e57c0
0e57b4  extr #0x1
0e57b6  mov 0xff86,#0x7
0e57ba  extr #0x1
0e57bc  bset 0xff86.0x6
0e57be  rets
*/
