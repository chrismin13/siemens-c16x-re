// cam_diag_temp_limits @ 0bbfa0  (50 bytes)

/* 1s lookup of cam diagnostic RPM min/max (0xFBCAE->0xE1A5, 0xFBC4C->0xE1A6, 1504..4992 rpm) vs oil
   temp 0xE2D4 (S75 twin 0bf636) */

void cam_diag_temp_limits(void)

{
  undefined1 uVar1;
  
  uVar1 = DAT_00e2d4;
  lib_axis_set_a_u8(0x16a7,0x3d,uVar1);
  uVar1 = lib_split1d_u8(0x3cae,0x3e);
  v_cam_diag_rpm_min = uVar1;
  uVar1 = lib_split1d_u8(0x3c4c,0x3e);
  v_cam_diag_rpm_max = uVar1;
  return;
}


/* ---- disassembly ----
0bbfa0  mov r12,#0x16a7
0bbfa4  mov r13,#0x3d
0bbfa8  movbz r14,0xe2d4
0bbfac  calls 0x0973ea
0bbfb0  mov r12,#0x3cae
0bbfb4  mov r13,#0x3e
0bbfb8  calls 0x0975ec
0bbfbc  movb 0xe1a5,RL4
0bbfc0  mov r12,#0x3c4c
0bbfc4  mov r13,#0x3e
0bbfc8  calls 0x0975ec
0bbfcc  movb 0xe1a6,RL4
0bbfd0  rets
*/
