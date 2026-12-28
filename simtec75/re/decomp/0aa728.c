// cam_adapt_rec_clr @ 0aa728  (16 bytes)

/* per cam phaser init: zeroes struct +0x89 and +0x8a (adaptation record state) */

void cam_adapt_rec_clr(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(v_cam_struct_ptr + 0x8aU & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(sVar1 + 0x89U & 0x3fff) + 0x70000) = 0;
  return;
}


/* ---- disassembly ----
0aa728  mov r12,0xd676
0aa72c  movb RL1,#0x0
0aa72e  movb [r12+#0x8a],RL1
0aa732  movb [r12+#0x89],RL1
0aa736  rets
*/
