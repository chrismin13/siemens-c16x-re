// diag_ram_dl_addr_check @ 0de326  (26 bytes)

/* KWP flash-loader address check: returns 0 only if 32-bit upload address (R13:R12) == 0x00202000
   (external RAM loader base) */

undefined4 diag_ram_dl_addr_check(ushort param_1,short param_2)

{
  short sVar1;
  
  sVar1 = (param_2 + -0x20) - (ushort)(param_1 < 0x2000);
  return CONCAT22(sVar1,CONCAT11((char)(param_1 + 0xe000 >> 8),sVar1 != 0 || param_1 + 0xe000 != 0))
  ;
}


/* ---- disassembly ----
0de326  mov [-r0],r6
0de328  movb RL6,#0x1
0de32a  mov r4,r12
0de32c  mov r5,r13
0de32e  sub r4,#0x2000
0de332  subc r5,#0x20
0de336  jmpr cc_NE,0x0de33a
0de338  movb RL6,#0x0
0de33a  LAB_0de33a: movb RL4,RL6
0de33c  mov r6,[r0+]
0de33e  rets
*/
