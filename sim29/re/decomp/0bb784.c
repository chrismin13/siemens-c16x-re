// cam_diag_ptrs_init @ 0bb784  (38 bytes)

/* Binds persistent cam diagnostic counter pointers (0xC326 in / 0xC328 ex) into phaser structs (S75
   twin 0be954) */

void cam_diag_ptrs_init(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  if (sVar1 == -0x3482) {
    uRam0f0c5c = 0xc326;
  }
  sVar1 = v_cam_struct_ptr;
  if (sVar1 == -0x336c) {
    uRam0f0d72 = 0xc328;
  }
  return;
}


/* ---- disassembly ----
0bb784  mov r4,0xcdac
0bb788  cmp r4,#0xcb7e
0bb78c  jmpr cc_NE,0x0bb796
0bb78e  mov r5,#0xc326
0bb792  mov [r4+#0xde],r5
0bb796  LAB_0bb796: mov r4,0xcdac
0bb79a  cmp r4,#0xcc94
0bb79e  jmpr cc_NE,0x0bb7a8
0bb7a0  mov r5,#0xc328
0bb7a4  mov [r4+#0xde],r5
0bb7a8  LAB_0bb7a8: rets
*/
