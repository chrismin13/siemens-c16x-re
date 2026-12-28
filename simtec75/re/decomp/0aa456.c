// cam_drift_pos_init @ 0aa456  (14 bytes)

/* per cam phaser: initializes drift-meas start angle [r13+#0xb6] from nominal park ptr [r12]
   (70104/70103) */

void cam_drift_pos_init(ushort *param_1)

{
  *(undefined1 *)((uint3)(v_cam_struct_ptr + 0xb6U & 0x3fff) + 0x70000) =
       *(undefined1 *)((uint3)(*param_1 & 0x3fff) + 0x70000);
  return;
}


/* ---- disassembly ----
0aa456  mov r13,0xd676
0aa45a  mov r12,[r12]
0aa45c  movb RL1,[r12]
0aa45e  movb [r13+#0xb6],RL1
0aa462  rets
*/
