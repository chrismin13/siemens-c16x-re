// cam_in_dpid_angle @ 0bf8f4  (68 bytes)

/* task 0x7E: add DPID offset cal 0x708E8 to intake raw/filt/target angles -> C956..C958 */

void cam_in_dpid_angle(void)

{
  undefined2 uVar1;
  
  uVar1 = lib_add_u16_s16_sat_u16(v_cam_in_pos_raw,c_cam_in_dpid_ofs);
  v_cam_in_pos_raw_dpid = lib_u16_to_u8_sat(uVar1);
  uVar1 = lib_add_u16_s16_sat_u16(v_cam_in_pos_filt,c_cam_in_dpid_ofs);
  v_cam_in_pos_dpid = lib_u16_to_u8_sat(uVar1);
  uVar1 = lib_add_u16_s16_sat_u16(v_cam_in_tgt,c_cam_in_dpid_ofs);
  v_cam_in_tgt_dpid = lib_u16_to_u8_sat(uVar1);
  return;
}


/* ---- disassembly ----
0bf8f4  movbz r12,0xd40e
0bf8f8  mov r13,0x8e8
0bf8fc  calls 0x0a42f4
0bf900  mov r12,r4
0bf902  calls 0x0a4c94
0bf906  movb 0xc956,RL4
0bf90a  movbz r12,0xd41e
0bf90e  mov r13,0x8e8
0bf912  calls 0x0a42f4
0bf916  mov r12,r4
0bf918  calls 0x0a4c94
0bf91c  movb 0xc957,RL4
0bf920  movbz r12,0xd508
0bf924  mov r13,0x8e8
0bf928  calls 0x0a42f4
0bf92c  mov r12,r4
0bf92e  calls 0x0a4c94
0bf932  movb 0xc958,RL4
0bf936  rets
*/
