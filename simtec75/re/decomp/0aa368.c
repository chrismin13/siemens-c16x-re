// cam_hold_adapt_learn @ 0aa368  (238 bytes)

/* Learns the valve drive that holds one cam still, only in normal cam control (0xD3EA = 2). It
   picks one of 16 cells by the estimated valve temperature 0xC1E1 (axis 0x74222) and adds two found
   corrections (+0x9A and +0xB2) to that cell, each once until it has gone back to 0. The cell stays
   between 0x705E6 (35 %) and 0x705E4 (65 %). cam_pwm_output 0c02a2 adds the cell minus 0x8000 to
   the valve drive */

void cam_hold_adapt_learn(void)

{
  short sVar1;
  undefined2 uVar2;
  
  sVar1 = v_cam_struct_ptr;
  if (v_cam_ctrl_state == 2) {
    if (*(char *)((uint3)(v_cam_struct_ptr + 0xaaU & 0x3fff) + 0x70000) == '\0') {
      *(undefined1 *)((uint3)(v_cam_struct_ptr + 0xaaU & 0x3fff) + 0x70000) = 1;
      *(undefined1 *)((uint3)(sVar1 + 0xa9U & 0x3fff) + 0x70000) = 1;
      *(undefined1 *)((uint3)(sVar1 + 0xa8U & 0x3fff) + 0x70000) = 1;
    }
    lib_axis_set_a_u8(0x222,0x1d,v_cam_sol_temp);
    if (*(short *)((uint3)(sVar1 + 0x9aU & 0x3fff) + 0x70000) == 0) {
      *(undefined1 *)((uint3)(sVar1 + 0xa8U & 0x3fff) + 0x70000) = 0;
    }
    else if (*(char *)((uint3)(sVar1 + 0xa8U & 0x3fff) + 0x70000) == '\0') {
      uVar2 = lib_add_u16_s16_sat_u16
                        (*(undefined2 *)
                          ((uint3)(*(short *)((uint3)(sVar1 + 0xa6U & 0x3fff) + 0x70000) +
                                   (ushort)v_lib_axis_a_idx * 2 & 0x3fff) + 0x70000),
                         *(undefined2 *)(sVar1 + 0x9aU));
      uVar2 = lib_clamp_u16(uVar2,c_cam_hold_duty_min,c_cam_hold_duty_max);
      *(undefined2 *)
       ((uint3)(*(short *)((uint3)(sVar1 + 0xa6U & 0x3fff) + 0x70000) + (ushort)v_lib_axis_a_idx * 2
               & 0x3fff) + 0x70000) = uVar2;
      *(undefined1 *)((uint3)(sVar1 + 0xa8U & 0x3fff) + 0x70000) = 1;
    }
    if (*(short *)((uint3)(sVar1 + 0xb2U & 0x3fff) + 0x70000) == 0) {
      *(undefined1 *)((uint3)(sVar1 + 0xa9U & 0x3fff) + 0x70000) = 0;
    }
    else if (*(char *)((uint3)(sVar1 + 0xa9U & 0x3fff) + 0x70000) == '\0') {
      uVar2 = lib_add_u16_s16_sat_u16
                        (*(undefined2 *)
                          ((uint3)(*(short *)((uint3)(sVar1 + 0xa6U & 0x3fff) + 0x70000) +
                                   (ushort)v_lib_axis_a_idx * 2 & 0x3fff) + 0x70000),
                         *(undefined2 *)(sVar1 + 0xb2U));
      uVar2 = lib_clamp_u16(uVar2,c_cam_hold_duty_min,c_cam_hold_duty_max);
      *(undefined2 *)
       ((uint3)(*(short *)((uint3)(sVar1 + 0xa6U & 0x3fff) + 0x70000) + (ushort)v_lib_axis_a_idx * 2
               & 0x3fff) + 0x70000) = uVar2;
      *(undefined1 *)((uint3)(sVar1 + 0xa9U & 0x3fff) + 0x70000) = 1;
    }
  }
  else {
    *(undefined1 *)((uint3)(v_cam_struct_ptr + 0xaaU & 0x3fff) + 0x70000) = 0;
  }
  return;
}


/* ---- disassembly ----
0aa368  mov [-r0],r9
0aa36a  mov [-r0],r8
0aa36c  mov r8,0xd676
0aa370  mov r12,0xd3ea
0aa374  cmp r12,#0x2
0aa376  jmpa cc_NE,0x0aa44a
0aa37a  mov r12,r8
0aa37c  add r12,#0xaa
0aa380  movb RL1,[r12]
0aa382  jmpr cc_NE,0x0aa390
0aa384  movb RL1,#0x1
0aa386  movb [r12],RL1
0aa388  movb [r8+#0xa9],RL1
0aa38c  movb [r8+#0xa8],RL1
0aa390  LAB_0aa390: mov r12,#0x222
0aa394  mov r13,#0x1d
0aa398  movbz r14,0xc1e1
0aa39c  calls 0x0a3002
0aa3a0  mov r12,r8
0aa3a2  add r12,#0x9a
0aa3a6  mov r9,[r12]
0aa3a8  jmpr cc_NE,0x0aa3b2
0aa3aa  movb RL1,#0x0
0aa3ac  movb [r8+#0xa8],RL1
0aa3b0  jmpr cc_UC,0x0aa3f4
0aa3b2  LAB_0aa3b2: mov r9,r8
0aa3b4  add r9,#0xa8
0aa3b8  movb RL1,[r9]
0aa3ba  jmpr cc_NE,0x0aa3f4
0aa3bc  mov [-r0],r12
0aa3be  mov r13,[r8+#0xa6]
0aa3c2  movbz r14,0xcc45
0aa3c6  shl r14,#0x1
0aa3c8  add r13,r14
0aa3ca  mov r12,[r13]
0aa3cc  mov r13,[r0+]
0aa3ce  mov r13,[r13]
0aa3d0  calls 0x0a42f4
0aa3d4  mov r12,r4
0aa3d6  mov r13,0x5e6
0aa3da  mov r14,0x5e4
0aa3de  calls 0x0a478a
0aa3e2  mov r12,[r8+#0xa6]
0aa3e6  movbz r13,0xcc45
0aa3ea  shl r13,#0x1
0aa3ec  add r12,r13
0aa3ee  mov [r12],r4
0aa3f0  movb RL1,#0x1
0aa3f2  movb [r9],RL1
0aa3f4  LAB_0aa3f4: mov r12,r8
0aa3f6  add r12,#0xb2
0aa3fa  mov r9,[r12]
0aa3fc  jmpr cc_NE,0x0aa406
0aa3fe  movb RL1,#0x0
0aa400  movb [r8+#0xa9],RL1
0aa404  jmpr cc_UC,0x0aa450
0aa406  LAB_0aa406: mov r9,r8
0aa408  add r9,#0xa9
0aa40c  movb RL1,[r9]
0aa40e  jmpr cc_NE,0x0aa450
0aa410  mov [-r0],r12
0aa412  mov r13,[r8+#0xa6]
0aa416  movbz r14,0xcc45
0aa41a  shl r14,#0x1
0aa41c  add r13,r14
0aa41e  mov r12,[r13]
0aa420  mov r13,[r0+]
0aa422  mov r13,[r13]
0aa424  calls 0x0a42f4
0aa428  mov r12,r4
0aa42a  mov r13,0x5e6
0aa42e  mov r14,0x5e4
0aa432  calls 0x0a478a
0aa436  mov r12,[r8+#0xa6]
0aa43a  movbz r8,0xcc45
0aa43e  shl r8,#0x1
0aa440  add r12,r8
0aa442  mov [r12],r4
0aa444  movb RL1,#0x1
0aa446  movb [r9],RL1
0aa448  jmpr cc_UC,0x0aa450
0aa44a  LAB_0aa44a: movb RL1,#0x0
0aa44c  movb [r8+#0xaa],RL1
0aa450  LAB_0aa450: mov r8,[r0+]
0aa452  mov r9,[r0+]
0aa454  rets
*/
