// thr_tps_scale @ 0ad0fc  (86 bytes)

/* 0xD0C2 = (TPS1 - stop 0xE494)*cal 0x707EE>>10, 0xD0C4 = (stop 0xE496 - TPS2)*...; clamp 0..cal
   0x707EA */

void thr_tps_scale(void)

{
  undefined2 uVar1;
  
  uVar1 = lib_sub_sat_u16(v_tps1_raw,v_thr_zero_tps1);
  uVar1 = lib_mul_u16_shrn_sat(uVar1,c_thr_angle_gain,10);
  v_thr_angle_tps1 = lib_clamp_u16(uVar1,0,c_thr_angle_max);
  uVar1 = lib_sub_sat_u16(v_thr_zero_tps2,v_tps2_raw);
  uVar1 = lib_mul_u16_shrn_sat(uVar1,c_thr_angle_gain,10);
  v_thr_angle_tps2 = lib_clamp_u16(uVar1,0,c_thr_angle_max);
  return;
}


/* ---- disassembly ----
0ad0fc  mov r12,0xd0c6
0ad100  mov r13,0xe494
0ad104  calls 0x0a4eb2
0ad108  mov r12,r4
0ad10a  mov r13,0x7ee
0ad10e  mov r14,#0xa
0ad110  calls 0x0a4b52
0ad114  mov r12,r4
0ad116  mov r13,0xff1c
0ad11a  mov r14,0x7ea
0ad11e  calls 0x0a478a
0ad122  mov 0xd0c2,r4
0ad126  mov r12,0xe496
0ad12a  mov r13,0xd0c8
0ad12e  calls 0x0a4eb2
0ad132  mov r12,r4
0ad134  mov r13,0x7ee
0ad138  mov r14,#0xa
0ad13a  calls 0x0a4b52
0ad13e  mov r12,r4
0ad140  mov r13,0xff1c
0ad144  mov r14,0x7ea
0ad148  calls 0x0a478a
0ad14c  mov 0xd0c4,r4
0ad150  rets
*/
