// cam_diag_stop_reset @ 0be9e4  (22 bytes)

/* engine-stop reset of per-phaser diag flags (+0xD9 and optional +0xDA per cal 0x70478) */

void cam_diag_stop_reset(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(v_cam_struct_ptr + 0xd9U & 0x3fff) + 0x70000) = 0;
  if (c_cam_diag_stop_clr_en != '\0') {
    *(undefined1 *)((uint3)(sVar1 + 0xdaU & 0x3fff) + 0x70000) = 0;
  }
  return;
}


/* ---- disassembly ----
0be9e4  mov r12,0xd676
0be9e8  movb RL1,#0x0
0be9ea  movb [r12+#0xd9],RL1
0be9ee  movb RL2,0x478
0be9f2  jmpr cc_EQ,0x0be9f8
0be9f4  movb [r12+#0xda],RL1
0be9f8  LAB_0be9f8: rets
*/
