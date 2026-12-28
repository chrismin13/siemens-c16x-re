// cam_dither_stop_reset @ 0c0292  (16 bytes)

/* clear per-phaser dither state bytes (+0xBE, +0xBF) on engine stop */

void cam_dither_stop_reset(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(v_cam_struct_ptr + 0xbfU & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(sVar1 + 0xbeU & 0x3fff) + 0x70000) = 0;
  return;
}


/* ---- disassembly ----
0c0292  mov r12,0xd676
0c0296  movb RL1,#0x0
0c0298  movb [r12+#0xbf],RL1
0c029c  movb [r12+#0xbe],RL1
0c02a0  rets
*/
