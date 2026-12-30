// cam_adapt_stop_reset @ 0b8e3c  (34 bytes)

/* Engine-stop reset of per-bank cam hold-duty adaptation accumulators (+0xB2/+0xB6=0, +0xAE=0xFFFF)
    */

void cam_adapt_stop_reset(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(sVar1 + 0xb9U & 0x3fff) + 0xf0000) = 1;
  *(undefined1 *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000) = 1;
  *(undefined2 *)((uint3)(sVar1 + 0xb6U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0xb2U & 0x3fff) + 0xf0000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0xaeU & 0x3fff) + 0xf0000) = 0xffff;
  return;
}


/* ---- disassembly ----
0b8e3c  mov r12,0xcdac
0b8e40  movb RL4,#0x1
0b8e42  movb [r12+#0xb9],RL4
0b8e46  movb [r12+#0xb8],RL4
0b8e4a  mov r4,#0x0
0b8e4c  mov [r12+#0xb6],r4
0b8e50  mov [r12+#0xb2],r4
0b8e54  mov r4,#0xffff
0b8e58  mov [r12+#0xae],r4
0b8e5c  rets
*/
