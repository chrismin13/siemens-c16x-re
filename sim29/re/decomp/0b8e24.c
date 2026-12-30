// cam_adapt_init @ 0b8e24  (24 bytes)

/* Power-on init of per-bank cam hold-duty adaptation flags (+0xB8/+0xB9=1, +0xAE=0xFFFF) */

void cam_adapt_init(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(sVar1 + 0xb9U & 0x3fff) + 0xf0000) = 1;
  *(undefined1 *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000) = 1;
  *(undefined2 *)((uint3)(sVar1 + 0xaeU & 0x3fff) + 0xf0000) = 0xffff;
  return;
}


/* ---- disassembly ----
0b8e24  mov r12,0xcdac
0b8e28  movb RL4,#0x1
0b8e2a  movb [r12+#0xb9],RL4
0b8e2e  movb [r12+#0xb8],RL4
0b8e32  mov r4,#0xffff
0b8e36  mov [r12+#0xae],r4
0b8e3a  rets
*/
