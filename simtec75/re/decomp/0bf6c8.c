// cam_vel_pos_seed @ 0bf6c8  (24 bytes)

/* seed previous cam angle (+0xF6, param+0x38) = arg<<8 for angular velocity calc */

void cam_vel_pos_seed(short param_1)

{
  short sVar1;
  
  sVar1 = v_cam_param_ptr;
  *(short *)((uint3)(v_cam_struct_ptr + 0xf6U & 0x3fff) + 0x70000) = param_1 << 8;
  *(short *)((uint3)(sVar1 + 0x38U & 0x3fff) + 0x70000) = param_1 << 8;
  return;
}


/* ---- disassembly ----
0bf6c8  mov r14,0xd676
0bf6cc  mov r13,0xd674
0bf6d0  mov r1,r12
0bf6d2  movbz r15,RL1
0bf6d4  shl r15,#0x8
0bf6d6  mov [r14+#0xf6],r15
0bf6da  mov [r13+#0x38],r15
0bf6de  rets
*/
