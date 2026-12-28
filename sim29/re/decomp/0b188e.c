// FUN_0b188e @ 0b188e  (70 bytes)

void FUN_0b188e(void)

{
  if (DAT_00225a != '\0') {
    FUN_0b17cc((short)&UNK_00c7cc,0x72);
    FUN_0b17cc((short)&UNK_00c7d6,0x73);
    FUN_0b17cc((short)&UNK_00c7e0,0x79);
    FUN_0b17cc((short)&UNK_00c7ea,0x7a);
    FUN_0b17cc((short)&UNK_00c7f4,0x7b);
  }
  return;
}


/* ---- disassembly ----
0b188e  movb RL4,0x225a
0b1892  cmpb RL4,#0x0
0b1894  jmpr cc_EQ,0x0b18d2
0b1896  mov r12,#0xc7cc
0b189a  mov r13,#0x72
0b189e  calls 0x0b17cc
0b18a2  mov r12,#0xc7d6
0b18a6  mov r13,#0x73
0b18aa  calls 0x0b17cc
0b18ae  mov r12,#0xc7e0
0b18b2  mov r13,#0x79
0b18b6  calls 0x0b17cc
0b18ba  mov r12,#0xc7ea
0b18be  mov r13,#0x7a
0b18c2  calls 0x0b17cc
0b18c6  mov r12,#0xc7f4
0b18ca  mov r13,#0x7b
0b18ce  calls 0x0b17cc
0b18d2  LAB_0b18d2: rets
*/
