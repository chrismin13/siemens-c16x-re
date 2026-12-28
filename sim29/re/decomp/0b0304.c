// FUN_0b0304 @ 0b0304  (24 bytes)

void FUN_0b0304(void)

{
  DAT_00c3d0 = 10;
  FUN_0b03dc(0xffff);
  FUN_0b17ba();
  FUN_0aff30();
  return;
}


/* ---- disassembly ----
0b0304  movb RL4,#0xa
0b0306  movb 0xc3d0,RL4
0b030a  mov r12,#0xffff
0b030e  calls 0x0b03dc
0b0312  calls 0x0b17ba
0b0316  calls 0x0aff30
0b031a  rets
*/
