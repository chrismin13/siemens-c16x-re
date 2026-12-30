// cam_pos_ctrl_init @ 0ba0fc  (76 bytes)

/* Sets bank channel ID (+0x34 = 1 in / 2 ex), clears +0x66, and calls cam_park_target (0bb1c0) */

void cam_pos_ctrl_init(void)

{
  char cVar1;
  short sVar2;
  short sVar3;
  
  sVar3 = v_cam_struct_ptr;
  sVar2 = v_cam_param_ptr;
  if (sVar2 == -0x3394) {
    *(undefined2 *)((uint3)(sVar3 + 0x34U & 0x3fff) + 0xf0000) = 1;
  }
  if (sVar2 == -0x327e) {
    *(undefined2 *)((uint3)(sVar3 + 0x34U & 0x3fff) + 0xf0000) = 2;
  }
  *(undefined1 *)((uint3)(sVar3 + 0x66U & 0x3fff) + 0xf0000) = 0;
  if (sVar3 == -0x3482) {
    cam_park_target();
  }
  if ((sVar3 == -0x336c) && (cVar1 = v_cam_in_struct, cVar1 != '\0')) {
    cam_park_target();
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
