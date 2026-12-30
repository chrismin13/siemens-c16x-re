// ign_opt_angle @ 0b3526  (120 bytes)

/* 10 ms (0b30dc): optimum (MBT+40) spark map 0xF9CB8 (16x12 rpm x load) + lambda offset 0xF9D78
   (flat 0) -> 0xE163 (+40 headroom bias) */

void ign_opt_angle(void)

{
  short sVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar2 = DAT_00d02c;
  lib_axis_set_a_u16(0xffa,0x3d,uVar2);
  uVar4 = lib_split1d_u8((short)&c_ped_corr_dyn_tol,0x3e);
  uVar3 = v_rpm_u8;
  lib_axis_set_a_u8(0x12e1,0x3d,uVar3);
  uVar3 = v_air_charge._1_1_;
  lib_axis_set_b_u8(0x1092,0x3d,uVar3);
  uVar5 = lib_split2d_u8((short)&DAT_0f1cb8,0x3e);
  sVar1 = (uVar5 & 0xff) + (uVar4 & 0xff) + -0x80;
  if (sVar1 < 0x100) {
    if (sVar1 < 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = (undefined1)sVar1;
    }
  }
  else {
    uVar3 = 0xff;
  }
  v_ign_opt_map_out = uVar3;
  return;
}


/* ---- disassembly ----
0b3526  mov [-r0],r9
0b3528  mov r12,#0xffa
0b352c  mov r13,#0x3d
0b3530  mov r14,0xd02c
0b3534  calls 0x09749e
0b3538  mov r12,#0x1d78
0b353c  mov r13,#0x3e
0b3540  calls 0x0975ec
0b3544  movbz r9,RL4
0b3546  mov r12,#0x12e1
0b354a  mov r13,#0x3d
0b354e  movbz r14,0xe2c0
0b3552  calls 0x0973ea
0b3556  mov r12,#0x1092
0b355a  mov r13,#0x3d
0b355e  movbz r14,0xd047
0b3562  calls 0x09738c
0b3566  mov r12,#0x1cb8
0b356a  mov r13,#0x3e
0b356e  calls 0x097624
0b3572  movbz r4,RL4
0b3574  add r4,r9
0b3576  sub r4,#0x80
0b357a  mov r9,r4
0b357c  cmp r9,#0xff
0b3580  jmpr cc_SLE,0x0b358a
0b3582  jmpr cc_UC,0x0b3584
0b3584  LAB_0b3584: mov r4,#0xff
0b3588  jmpr cc_UC,0x0b3596
0b358a  LAB_0b358a: cmp r9,#0x0
0b358c  jmpr cc_SGE,0x0b3594
0b358e  jmpr cc_UC,0x0b3590
0b3590  LAB_0b3590: mov r4,#0x0
0b3592  jmpr cc_UC,0x0b3596
0b3594  LAB_0b3594: mov r4,r9
0b3596  LAB_0b3596: movb 0xe163,RL4
0b359a  mov r9,[r0+]
0b359c  rets
*/
