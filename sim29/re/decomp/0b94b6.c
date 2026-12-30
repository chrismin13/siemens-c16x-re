// cam_drift_pos_init @ 0b94b6  (14 bytes)

/* Seeds per-bank drift start angle (+0xCE) to bank park angle from param block (0x92ECE/0x92ED2;
   S75 twin 0aa456) */

void cam_drift_pos_init(ushort param_1)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(sVar1 + 0xceU & 0x3fff) + 0xf0000) =
       *(undefined1 *)((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000)
  ;
  return;
}


/* ---- disassembly ----
0b94b6  mov r13,0xcdac
0b94ba  mov r4,[r12]
0b94bc  movb RL5,[r4]
0b94be  movb [r13+#0xce],RL5
0b94c2  rets
*/
