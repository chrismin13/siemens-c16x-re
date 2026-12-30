// knk_retard_step_lookup @ 0c1e28  (74 bytes)

/* Looks up knock fast-retard step 0xE211 (0.375 degCA/LSB) from 16x12 maps 0x71F8 (0xF99B0, load
   18..68) or 0x7204 (0xF9A70, load >=69), else 0xF1A8A (0) */

void knk_retard_step_lookup(void)

{
  undefined2 uVar1;
  byte bVar2;
  undefined1 uVar3;
  
  bVar2 = v_air_load_u8;
  if (bVar2 < c_knk_step_lo_load_cut) {
    v_knk_ret_step = c_knk_ret_step_default;
    return;
  }
  bVar2 = v_air_load_u8;
  if (c_knk_step_hi_load_cut <= bVar2) {
    uVar3 = v_rpm_u8;
    uVar1 = v_knk_excess_ratio;
    uVar3 = lib_map2d_u8_x8y16(0x7204,uVar3,uVar1);
    v_knk_ret_step = uVar3;
    return;
  }
  uVar3 = v_rpm_u8;
  uVar1 = v_knk_excess_ratio;
  uVar3 = lib_map2d_u8_x8y16(0x71f8,uVar3,uVar1);
  v_knk_ret_step = uVar3;
  return;
}


/* ---- disassembly ----
0c1e28  movb RL4,0xe254
0c1e2c  cmpb RL4,0x1ad6
0c1e30  jmpr cc_NC,0x0c1e3c
0c1e32  movb RL5,0x1a8a
0c1e36  movb 0xe211,RL5
0c1e3a  ret
0c1e3c  LAB_0c1e3c: movb RL4,0xe254
0c1e40  cmpb RL4,0x1ad7
0c1e44  jmpr cc_NC,0x0c1e5c
0c1e46  mov r12,#0x71f8
0c1e4a  movbz r13,0xe2c0
0c1e4e  mov r14,0xcdfc
0c1e52  calls 0x097a54
0c1e56  movb 0xe211,RL4
0c1e5a  ret
0c1e5c  LAB_0c1e5c: mov r12,#0x7204
0c1e60  movbz r13,0xe2c0
0c1e64  mov r14,0xcdfc
0c1e68  calls 0x097a54
0c1e6c  movb 0xe211,RL4
0c1e70  ret
*/
