// air_manif_vol_corr_calc @ 0c8c66  (210 bytes)

/* Segment (0c7c3e): computes manifold volume factor 0xD0C2 (0xF0F82 RPMxpratio * 0xF1042
   RPMxIAT_K), dynamic wall offset 0xD0C4 (0x934CA * ECT 0x934D6), and scaled segment time 0xD0C6 */

void air_manif_vol_corr_calc(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  short sVar5;
  
  sVar5 = DAT_00cb74;
  uVar2 = v_rpm_u16;
  lib_axis_set_a_u16(0x11c6,0x3d,uVar2);
  uVar2 = DAT_00d05a;
  lib_axis_set_b_u16(0x85c,0x3d,uVar2);
  uVar2 = lib_split2d_u16(0xf82,0x3c);
  lib_axis_set_b_u16(0xe60,0x3d,sVar5 + 0x136);
  uVar3 = lib_split2d_u16((short)&m_air_vol_temp_data,0x3c);
  uVar2 = lib_mul_u16_shr15_sat(uVar2,uVar3);
  v_air_manif_vol_corr = uVar2;
  uVar1 = v_ect;
  uVar4 = lib_map1d_u8_x8(0x74d6,uVar1);
  uVar2 = v_rpm_u16;
  sVar5 = DAT_00d0ce;
  sVar5 = lib_map2d_u16_x16y16(0x74ca,uVar2,sVar5 + -0x8000);
  uVar2 = lib_mul_s16_shr8_sat(sVar5 + -0x8000,(uVar4 & 0xff) << 3);
  DAT_00d0c4 = uVar2;
  uVar4 = DAT_00fd74;
  if ((uVar4 & 0x400) == 0) {
    uVar4 = DAT_00fd74;
    if ((uVar4 & 0x200) == 0) {
      uVar2 = v_crk_seg_period_sc;
      DAT_00d0c6 = uVar2;
    }
    else {
      uVar2 = v_crk_seg_period_sc;
      uVar2 = lib_shl_sat_u16(uVar2,1);
      DAT_00d0c6 = uVar2;
    }
  }
  else {
    uVar2 = v_crk_seg_period_sc;
    uVar2 = lib_shl_sat_u16(uVar2,2);
    DAT_00d0c6 = uVar2;
  }
  return;
}


/* ---- disassembly ----
0c8c66  mov [-r0],r9
0c8c68  mov [-r0],r8
0c8c6a  mov [-r0],r7
0c8c6c  mov r7,0xcb74
0c8c70  add r7,#0x136
0c8c74  mov r12,#0x11c6
0c8c78  mov r13,#0x3d
0c8c7c  mov r14,0xd198
0c8c80  calls 0x09749e
0c8c84  mov r12,#0x85c
0c8c88  mov r13,#0x3d
0c8c8c  mov r14,0xd05a
0c8c90  calls 0x097440
0c8c94  mov r12,#0xf82
0c8c98  mov r13,#0x3c
0c8c9c  calls 0x0974f2
0c8ca0  mov r9,r4
0c8ca2  mov r12,#0xe60
0c8ca6  mov r13,#0x3d
0c8caa  mov r14,r7
0c8cac  calls 0x097440
0c8cb0  mov r12,#0x1042
0c8cb4  mov r13,#0x3c
0c8cb8  calls 0x0974f2
0c8cbc  mov r8,r4
0c8cbe  mov r12,r9
0c8cc0  mov r13,r8
0c8cc2  calls 0x098c60
0c8cc6  mov 0xd0c2,r4
0c8cca  mov r12,#0x74d6
0c8cce  movbz r13,0xe30e
0c8cd2  calls 0x0979ca
0c8cd6  movbz r4,RL4
0c8cd8  shl r4,#0x3
0c8cda  mov [-r0],r4
0c8cdc  mov r12,#0x74ca
0c8ce0  mov r13,0xd198
0c8ce4  mov r14,0xd0ce
0c8ce8  add r14,#0x8000
0c8cec  calls 0x09778e
0c8cf0  mov r12,r4
0c8cf2  add r12,#0x8000
0c8cf6  mov r13,[r0+]
0c8cf8  calls 0x098d14
0c8cfc  mov 0xd0c4,r4
0c8d00  jnb 0xfd74.0xa,0x0c8d14
0c8d04  mov r12,0xd19e
0c8d08  mov r13,#0x2
0c8d0a  calls 0x098f98
0c8d0e  mov 0xd0c6,r4
0c8d12  jmpr cc_UC,0x0c8d30
0c8d14  LAB_0c8d14: jnb 0xfd74.0x9,0x0c8d28
0c8d18  mov r12,0xd19e
0c8d1c  mov r13,#0x1
0c8d1e  calls 0x098f98
0c8d22  mov 0xd0c6,r4
0c8d26  jmpr cc_UC,0x0c8d30
0c8d28  LAB_0c8d28: mov r4,0xd19e
0c8d2c  mov 0xd0c6,r4
0c8d30  LAB_0c8d30: mov r7,[r0+]
0c8d32  mov r8,[r0+]
0c8d34  mov r9,[r0+]
0c8d36  rets
*/
