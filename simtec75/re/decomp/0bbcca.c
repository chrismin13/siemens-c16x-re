// idle_i_preload @ 0bbcca  (204 bytes)

/* (was idle_falling_rpm_damper) I-part preload, evaluated only on the pass the I part enters closed
   loop: 0xD3D0 = map(error 0xE170, filtered gradient 0xC937) * curve 0x78102(coolant)/256; maps
   0x91B4C/0x91B40 (A/C off, not engaged/engaged), 0x91B34/0x91B28 (A/C on); 0 before run time cal
   0x702FC = 2.5 s; coolant weight 0 at >= 60 C */

void idle_i_preload(void)

{
  undefined1 uVar1;
  short sVar2;
  
  if (c_idle_preload_time < v_run_time_100ms) {
    if ((v_tq_flags & 0x100) == 0) {
      if ((v_drv_flags & 0x2000) == 0) {
        sVar2 = lib_map2d_u16_x16y8(0x9b4c,v_idle_err + -0x8000,v_idle_grad_f + -0x80);
      }
      else {
        sVar2 = lib_map2d_u16_x16y8(0x9b40,v_idle_err + -0x8000,v_idle_grad_f + -0x80);
      }
    }
    else if ((v_drv_flags & 0x2000) == 0) {
      sVar2 = lib_map2d_u16_x16y8(0x9b34,v_idle_err + -0x8000,v_idle_grad_f + -0x80);
    }
    else {
      sVar2 = lib_map2d_u16_x16y8(0x9b28,v_idle_err + -0x8000,v_idle_grad_f + -0x80);
    }
    lib_axis_set_a_u8(0x428,0x1d,v_ect);
    uVar1 = lib_split1d_u8(0x102,0x1e);
    v_idle_i_preload = lib_mul_s16_u8_shr8(sVar2 + -0x8000,uVar1);
  }
  else {
    v_idle_i_preload = 0;
  }
  return;
}


/* ---- disassembly ----
0bbcca  mov [-r0],r8
0bbccc  mov [-r0],r6
0bbcce  movbz r12,0x2fc
0bbcd2  cmp r12,0xe742
0bbcd6  jmpa cc_NC,0x0bbd8c
0bbcda  jnb 0xfd70.0x8,0x0bbd1e
0bbcde  jnb 0xfd40.0xd,0x0bbd00
0bbce2  mov r12,#0x9b28
0bbce6  mov r13,0xe170
0bbcea  add r13,#0x8000
0bbcee  movb RL1,0xc937
0bbcf2  addb RL1,#0x80
0bbcf6  movbz r14,RL1
0bbcf8  calls 0x0a3da2
0bbcfc  mov r8,r4
0bbcfe  jmpr cc_UC,0x0bbd5c
0bbd00  LAB_0bbd00: mov r12,#0x9b34
0bbd04  mov r13,0xe170
0bbd08  add r13,#0x8000
0bbd0c  movb RL6,0xc937
0bbd10  addb RL6,#0x80
0bbd14  movbz r14,RL6
0bbd16  calls 0x0a3da2
0bbd1a  mov r8,r4
0bbd1c  jmpr cc_UC,0x0bbd5c
0bbd1e  LAB_0bbd1e: jnb 0xfd40.0xd,0x0bbd40
0bbd22  mov r12,#0x9b40
0bbd26  mov r13,0xe170
0bbd2a  add r13,#0x8000
0bbd2e  movb RL6,0xc937
0bbd32  addb RL6,#0x80
0bbd36  movbz r14,RL6
0bbd38  calls 0x0a3da2
0bbd3c  mov r8,r4
0bbd3e  jmpr cc_UC,0x0bbd5c
0bbd40  LAB_0bbd40: mov r12,#0x9b4c
0bbd44  mov r13,0xe170
0bbd48  add r13,#0x8000
0bbd4c  movb RL6,0xc937
0bbd50  addb RL6,#0x80
0bbd54  movbz r14,RL6
0bbd56  calls 0x0a3da2
0bbd5a  mov r8,r4
0bbd5c  LAB_0bbd5c: mov r12,#0x428
0bbd60  mov r13,#0x1d
0bbd64  movbz r14,0xcb55
0bbd68  calls 0x0a3002
0bbd6c  mov r12,#0x102
0bbd70  mov r13,#0x1e
0bbd74  calls 0x0a3168
0bbd78  movb RL6,RL4
0bbd7a  mov r12,r8
0bbd7c  add r12,#0x8000
0bbd80  movbz r13,RL6
0bbd82  calls 0x0a4970
0bbd86  mov 0xd3d0,r4
0bbd8a  jmpr cc_UC,0x0bbd90
0bbd8c  LAB_0bbd8c: mov 0xd3d0,0xff1c
0bbd90  LAB_0bbd90: mov r6,[r0+]
0bbd92  mov r8,[r0+]
0bbd94  rets
*/
