// cam_hold_adapt_init @ 0aa30a  (60 bytes)

/* Clears the learned holding-drive correction of one cam (chosen by 0xD676): sets the table pointer
   +0xA6 to 0xCF96 (intake) or 0xCFB6 (exhaust) and all 16 words to 0x8000 = no correction. Called
   when the learned cam values are cleared (0c0b46) */

void cam_hold_adapt_init(void)

{
  short sVar1;
  byte bVar2;
  
  sVar1 = v_cam_struct_ptr;
  if (v_cam_struct_ptr == -0x2bf4) {
    uRam0714b2 = 0xcf96;
  }
  if (v_cam_struct_ptr == -0x2ac0) {
    uRam0715e6 = 0xcfb6;
  }
  bVar2 = 0;
  do {
    *(undefined2 *)
     ((uint3)(*(short *)((uint3)(sVar1 + 0xa6U & 0x3fff) + 0x70000) + (ushort)bVar2 * 2 & 0x3fff) +
     0x70000) = 0x8000;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 0x10);
  return;
}


/* ---- disassembly ----
0aa30a  mov r12,0xd676
0aa30e  cmp r12,#0xd40c
0aa312  jmpr cc_NE,0x0aa31c
0aa314  mov r13,#0xcf96
0aa318  mov [r12+#0xa6],r13
0aa31c  LAB_0aa31c: cmp r12,#0xd540
0aa320  jmpr cc_NE,0x0aa32a
0aa322  mov r13,#0xcfb6
0aa326  mov [r12+#0xa6],r13
0aa32a  LAB_0aa32a: movb RL1,#0x0
0aa32c  LAB_0aa32c: mov r13,#0x8000
0aa330  mov r14,[r12+#0xa6]
0aa334  movbz r15,RL1
0aa336  shl r15,#0x1
0aa338  add r14,r15
0aa33a  mov [r14],r13
0aa33c  addb RL1,#0x1
0aa33e  cmpb RL1,#0x10
0aa342  jmpr cc_C,0x0aa32c
0aa344  rets
*/
