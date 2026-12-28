// air_charge_temp_corr @ 0c5d28  (208 bytes)

/* port air temperature from IAT and coolant weighted by (rpm, charge) maps -> density factor E0A2
   (1.0 at IAT 20 C, coolant 90 C); PT1 only while FDC2.13 (flags2 0x2000) */

void air_charge_temp_corr(void)

{
  undefined1 uVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  
  lib_axis_set_a_u8(0xddb,0x1c,v_rpm32);
  lib_axis_set_b_u16(0x1418,0x1c,v_air_charge_pred);
  uVar1 = lib_split2d_u8(0x1ace,0x1d);
  sVar2 = lib_mul_s16_u8_shr8((ushort)v_iat - (ushort)c_air_iat_ref,uVar1);
  uVar1 = lib_split2d_u8(0x1a8e,0x1d);
  sVar3 = lib_mul_s16_u8_shr8((ushort)v_ect - (ushort)c_air_wall_temp_corr_a,uVar1);
  sVar2 = sVar2 + sVar3 + 300 + (ushort)c_air_port_temp_ref;
  if (sVar2 < 1) {
    sVar2 = 0;
  }
  uVar4 = lib_div_shl16_rnd_sat((ushort)c_air_port_temp_ref * 0x10 + 0x12c0,sVar2 << 5);
  v_air_temp_corr_raw = lib_mul_u16_shr15_sat(uVar4,v_air_density_iat_ect);
  uVar4 = v_air_temp_corr_raw;
  if ((v_eng_flags2 & 0x2000) != 0) {
    lib_axis_set_a_u8(0xdd4,0x1c,v_rpm32);
    sVar2 = lib_split1d_u8(0x1945,0x1d);
    uVar4 = lib_lerp_u16(v_air_temp_corr_f,v_air_temp_corr_raw,sVar2 << 8);
  }
  v_air_temp_corr_f = uVar4;
  return;
}


/* ---- disassembly ----
0c5d28  mov [-r0],r8
0c5d2a  mov r12,#0xddb
0c5d2e  mov r13,#0x1c
0c5d32  movbz r14,0xcada
0c5d36  calls 0x0a3002
0c5d3a  mov r12,#0x1418
0c5d3e  mov r13,#0x1c
0c5d42  mov r14,0xd6de
0c5d46  calls 0x0a310a
0c5d4a  mov r12,#0x1ace
0c5d4e  mov r13,#0x1d
0c5d52  calls 0x0a31d8
0c5d56  movbz r13,RL4
0c5d58  movbz r12,0xcb4f
0c5d5c  movbz r14,0x3b9
0c5d60  sub r12,r14
0c5d62  calls 0x0a4970
0c5d66  mov r8,r4
0c5d68  mov r12,#0x1a8e
0c5d6c  mov r13,#0x1d
0c5d70  calls 0x0a31d8
0c5d74  movbz r13,RL4
0c5d76  movbz r12,0xcb55
0c5d7a  movbz r14,0x395
0c5d7e  sub r12,r14
0c5d80  calls 0x0a4970
0c5d84  add r8,r4
0c5d86  add r8,#0x12c
0c5d8a  movbz r12,0x39d
0c5d8e  add r8,r12
0c5d90  cmp r8,#0x0
0c5d92  jmpr cc_SGT,0x0c5d96
0c5d94  mov r8,#0x0
0c5d96  LAB_0c5d96: movbz r12,0x39d
0c5d9a  shl r12,#0x4
0c5d9c  add r12,#0x12c0
0c5da0  mov r13,r8
0c5da2  shl r13,#0x5
0c5da4  calls 0x0a4504
0c5da8  mov r12,r4
0c5daa  mov r13,0xe0a4
0c5dae  calls 0x0a4b7c
0c5db2  mov 0xe0b4,r4
0c5db6  jnb 0xfdc2.0xd,0x0c5dec
0c5dba  mov r12,#0xdd4
0c5dbe  mov r13,#0x1c
0c5dc2  movbz r14,0xcada
0c5dc6  calls 0x0a3002
0c5dca  mov r12,#0x1945
0c5dce  mov r13,#0x1d
0c5dd2  calls 0x0a3168
0c5dd6  movbz r14,RL4
0c5dd8  shl r14,#0x8
0c5dda  mov r12,0xe0a2
0c5dde  mov r13,0xe0b4
0c5de2  calls 0x0a438a
0c5de6  mov 0xe0a2,r4
0c5dea  jmpr cc_UC,0x0c5df4
0c5dec  LAB_0c5dec: mov r8,0xe0b4
0c5df0  mov 0xe0a2,r8
0c5df4  LAB_0c5df4: mov r8,[r0+]
0c5df6  ret
*/
