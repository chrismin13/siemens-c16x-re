// cam_struct_select @ 0bd414  (70 bytes)

/* sets struct +0x38 = 1 (intake 0xD504) or 2 (exhaust 0xD638), zeroes +0x6a, calls cam_park_target
   (0be5d2) */

void cam_struct_select(void)

{
  short sVar1;
  short sVar2;
  
  sVar2 = v_cam_struct_ptr;
  sVar1 = v_cam_param_ptr;
  if (v_cam_param_ptr == -0x2afc) {
    *(undefined2 *)((uint3)(v_cam_struct_ptr + 0x38U & 0x3fff) + 0x70000) = 1;
  }
  if (sVar1 == -0x29c8) {
    *(undefined2 *)((uint3)(sVar2 + 0x38U & 0x3fff) + 0x70000) = 2;
  }
  *(undefined1 *)((uint3)(sVar2 + 0x6aU & 0x3fff) + 0x70000) = 0;
  if (sVar2 == -0x2bf4) {
    cam_park_target();
  }
  if ((sVar2 == -0x2ac0) && (v_cam_in_struct != '\0')) {
    cam_park_target();
  }
  return;
}


/* ---- disassembly ----
0bd414  mov r12,0xd676
0bd418  mov r13,0xd674
0bd41c  cmp r13,#0xd504
0bd420  jmpr cc_NE,0x0bd428
0bd422  mov r14,#0x1
0bd424  mov [r12+#0x38],r14
0bd428  LAB_0bd428: cmp r13,#0xd638
0bd42c  jmpr cc_NE,0x0bd434
0bd42e  mov r13,#0x2
0bd430  mov [r12+#0x38],r13
0bd434  LAB_0bd434: movb RL1,#0x0
0bd436  movb [r12+#0x6a],RL1
0bd43a  cmp r12,#0xd40c
0bd43e  jmpr cc_NE,0x0bd448
0bd440  mov [-r0],r12
0bd442  calls 0x0be5d2
0bd446  mov r12,[r0+]
0bd448  LAB_0bd448: cmp r12,#0xd540
0bd44c  jmpr cc_NE,0x0bd458
0bd44e  movb RL1,0xd40c
0bd452  jmpr cc_EQ,0x0bd458
0bd454  calls 0x0be5d2
0bd458  LAB_0bd458: rets
*/
