// cam_ex_dpid_angle @ 0bf9ba  (74 bytes)

/* task 0x7F: subtract DPID offset cal 0x708E6 from exhaust raw/filt/target angles -> C959..C95B */

void cam_ex_dpid_angle(void)

{
  undefined2 uVar1;
  
  uVar1 = lib_add_u16_s16_sat_u16(v_cam_ex_pos_raw,-c_cam_ex_dpid_ofs);
  v_cam_ex_pos_raw_dpid = lib_u16_to_u8_sat(uVar1);
  uVar1 = lib_add_u16_s16_sat_u16(v_cam_ex_pos_filt,-c_cam_ex_dpid_ofs);
  v_cam_ex_pos_dpid = lib_u16_to_u8_sat(uVar1);
  uVar1 = lib_add_u16_s16_sat_u16(v_cam_ex_tgt,-c_cam_ex_dpid_ofs);
  v_cam_ex_tgt_dpid = lib_u16_to_u8_sat(uVar1);
  return;
}


/* ---- disassembly ----
0bf9ba  movbz r12,0xd542
0bf9be  mov r13,0x8e6
0bf9c2  neg r13
0bf9c4  calls 0x0a42f4
0bf9c8  mov r12,r4
0bf9ca  calls 0x0a4c94
0bf9ce  movb 0xc959,RL4
0bf9d2  movbz r12,0xd552
0bf9d6  mov r13,0x8e6
0bf9da  neg r13
0bf9dc  calls 0x0a42f4
0bf9e0  mov r12,r4
0bf9e2  calls 0x0a4c94
0bf9e6  movb 0xc95a,RL4
0bf9ea  movbz r12,0xd63c
0bf9ee  mov r13,0x8e6
0bf9f2  neg r13
0bf9f4  calls 0x0a42f4
0bf9f8  mov r12,r4
0bf9fa  calls 0x0a4c94
0bf9fe  movb 0xc95b,RL4
0bfa02  rets
*/
