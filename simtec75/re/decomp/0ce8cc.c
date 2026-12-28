// sens_ecu_temp_calc @ 0ce8cc  (28 bytes)

/* called by sys_start_conditions (1 s): converts 0xCED8<<2 -> 0xE454 via NTC map 0x92076
   (raw*0.75-48 C) -> 0xCB49; unpopulated/pinned 0xCED8=255 -> 0xE454=1020 -> 0xCB49=37 (-20.25 C)
   on snap_keyon.log and 0xCB49 has no other readers */

void sens_ecu_temp_calc(void)

{
  v_ecu_temp_adc_q2 = (ushort)DAT_00ced8 << 2;
  v_ecu_temp = lib_map1d_u8_x16(0xa076,v_ecu_temp_adc_q2);
  return;
}


/* ---- disassembly ----
0ce8cc  movbz r12,0xced8
0ce8d0  shl r12,#0x2
0ce8d2  mov 0xe454,r12
0ce8d6  mov r12,#0xa076
0ce8da  mov r13,0xe454
0ce8de  calls 0x0a3524
0ce8e2  movb 0xcb49,RL4
0ce8e6  rets
*/
