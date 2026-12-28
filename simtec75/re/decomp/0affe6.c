// tq_load_sum @ 0affe6  (22 bytes)

/* 0xE4BC = A/C 0xE5F6 + fan 0xE632 + alternator 0xE614 load torque (saturated); added to the loss
   torque by tq_loss_calc */

void tq_load_sum(void)

{
  v_tq_load_sum = lib_add3_sat_s16(v_ac_torque,v_tq_fan_load,v_tq_alt_load);
  return;
}


/* ---- disassembly ----
0affe6  mov r12,0xe5f6
0affea  mov r13,0xe632
0affee  mov r14,0xe614
0afff2  calls 0x0a432e
0afff6  mov 0xe4bc,r4
0afffa  rets
*/
