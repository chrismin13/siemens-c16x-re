// fuel_tc_thresh_adapt_calc @ 0d4c70  (128 bytes)

/* CORRECTS sens_e6d0_calc in 11_tq.tsv: 0xE6D4 = minimum base-fuel step (coolant); 0xE6D0 = 1.0
   (0x2000) + (start adapt 0xC1CC - 128) x map 0x73225 (all zero, so always 1.0) */

void fuel_tc_thresh_adapt_calc(void)

{
  char cVar1;
  ushort uVar2;
  
  lib_axis_set_a_u8(0xc02,0x1c,v_ect);
  v_fuel_tc_step_min = lib_split1d_u16((short)&m_fuel_tc_step_min,0x1c);
  if (((v_eng_flags & 2) == 0) && ((v_eng_flags & 1) == 0)) {
    lib_axis_set_a_u8(0xcd5,0x1c,v_ect_start);
    lib_axis_set_b_u8(0xcdc,0x1c,v_ect);
    cVar1 = lib_sub_u8_sat_s8(v_start_enrich_fac,0x80);
    uVar2 = lib_split2d_u8((short)&m_fuel_tc_adapt_weight,0x1c);
    v_fuel_tc_adapt_fac = lib_add_u16_s16_sat_u16(0x2000,(short)cVar1 * (uVar2 & 0xff));
  }
  return;
}


/* ---- disassembly ----
0d4c70  mov r12,#0xc02
0d4c74  mov r13,#0x1c
0d4c78  movbz r14,0xcb55
0d4c7c  calls 0x0a3002
0d4c80  mov r12,#0x1e94
0d4c84  mov r13,#0x1c
0d4c88  calls 0x0a31a0
0d4c8c  mov 0xe6d4,r4
0d4c90  jb 0xfdbe.0x1,0x0d4cee
0d4c94  jb 0xfdbe.0x0,0x0d4cee
0d4c98  mov r12,#0xcd5
0d4c9c  mov r13,#0x1c
0d4ca0  movbz r14,0xcb57
0d4ca4  calls 0x0a3002
0d4ca8  mov r12,#0xcdc
0d4cac  mov r13,#0x1c
0d4cb0  movbz r14,0xcb55
0d4cb4  calls 0x0a3058
0d4cb8  movbz r12,0xc1cc
0d4cbc  mov r13,#0x80
0d4cc0  calls 0x0a4e06
0d4cc4  movbs r12,RL4
0d4cc6  mov [-r0],r12
0d4cc8  mov r12,#0x3225
0d4ccc  mov r13,#0x1c
0d4cd0  calls 0x0a31d8
0d4cd4  movbz r12,RL4
0d4cd6  mov r13,[r0+]
0d4cd8  mul r13,r12
0d4cda  mov r12,0xfe0e
0d4cde  mov [-r0],r12
0d4ce0  mov r12,#0x2000
0d4ce4  mov r13,[r0+]
0d4ce6  calls 0x0a42f4
0d4cea  mov 0xe6d0,r4
0d4cee  LAB_0d4cee: rets
*/
