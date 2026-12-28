// FUN_0ba0fc @ 0ba0fc  (76 bytes)

void FUN_0ba0fc(void)

{
  char cVar1;
  short sVar2;
  short sVar3;
  
  sVar3 = DAT_00cdac;
  sVar2 = DAT_00cdaa;
  if (sVar2 == (short)&DAT_00cc6c) {
    *(undefined2 *)(uint3)(sVar3 + 0x34) = 1;
  }
  if (sVar2 == (short)&DAT_00cd82) {
    *(undefined2 *)(uint3)(sVar3 + 0x34) = 2;
  }
  *(undefined1 *)(uint3)(sVar3 + 0x66) = 0;
  if (sVar3 == (short)&DAT_00cb7e) {
    FUN_0bb1c0();
  }
  if ((sVar3 == (short)&DAT_00cc94) && (cVar1 = DAT_00cb7e, cVar1 != '\0')) {
    FUN_0bb1c0();
  }
  return;
}


/* ---- disassembly ----
0ba0fc  mov [-r0],r9
0ba0fe  mov [-r0],r8
0ba100  mov r8,0xcdac
0ba104  mov r9,0xcdaa
0ba108  cmp r9,#0xcc6c
0ba10c  jmpr cc_NE,0x0ba114
0ba10e  mov r4,#0x1
0ba110  mov [r8+#0x34],r4
0ba114  LAB_0ba114: cmp r9,#0xcd82
0ba118  jmpr cc_NE,0x0ba120
0ba11a  mov r4,#0x2
0ba11c  mov [r8+#0x34],r4
0ba120  LAB_0ba120: movb RL4,#0x0
0ba122  movb [r8+#0x66],RL4
0ba126  cmp r8,#0xcb7e
0ba12a  jmpr cc_NE,0x0ba130
0ba12c  calls 0x0bb1c0
0ba130  LAB_0ba130: cmp r8,#0xcc94
0ba134  jmpr cc_NE,0x0ba142
0ba136  movb RL4,0xcb7e
0ba13a  cmpb RL4,#0x0
0ba13c  jmpr cc_EQ,0x0ba142
0ba13e  calls 0x0bb1c0
0ba142  LAB_0ba142: mov r8,[r0+]
0ba144  mov r9,[r0+]
0ba146  rets
*/
