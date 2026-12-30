// tq_loss_start_temp @ 0d8cac  (38 bytes)

/* crank-start hook (0ddd88): cold-start friction add-on v_tq_loss_start (0xD37A) = split1d
   0xFE956(start_ECT 0xE310)-0x8000 (S75 0d35e8) */

void tq_loss_start_temp(void)

{
  undefined1 uVar1;
  short sVar2;
  
  uVar1 = v_ect_at_start;
  lib_axis_set_a_u8(0xb3a,0x3d,uVar1);
  sVar2 = lib_split1d_u16(0x2956,0x3f);
  v_tq_loss_start = sVar2 + -0x8000;
  return;
}


/* ---- disassembly ----
0d8cac  mov r12,#0xb3a
0d8cb0  mov r13,#0x3d
0d8cb4  movbz r14,0xe310
0d8cb8  calls 0x0973ea
0d8cbc  mov r12,#0x2956
0d8cc0  mov r13,#0x3f
0d8cc4  calls 0x0975b4
0d8cc8  add r4,#0x8000
0d8ccc  mov 0xd37a,r4
0d8cd0  rets
*/
