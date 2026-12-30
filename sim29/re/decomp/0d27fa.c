// sys_task_0e_10ms_sens_fuel @ 0d27fa  (40 bytes)

/* Task 0x0E (10 ms Q1 sensors & fuel): Ubatt 0dabe2, Vref diag 0dae54, fuel 10ms coord 0d3c3a,
   0c97f2, 0c922a, 0c7d9a, 0a03b4, 0d0008, TPS gradient 0d5dee */

void sys_task_0e_10ms_sens_fuel(void)

{
  ushort uVar1;
  
  sens_ubatt_calc();
  sens_vref_diag();
  fuel_task_10ms_coord();
  air_maf_fault_coord_10ms();
  air_maf_diag_10ms();
  air_model_10ms_task();
  brk_sw_diag_10ms();
  sens_pedal_calc_10ms();
  uVar1 = v_eng_wot_io_flags;
  v_eng_wot_io_flags = uVar1 | 8;
  thr_tps_grad_10ms();
  return;
}


/* ---- disassembly ----
0d27fa  calls 0x0dabe2
0d27fe  calls 0x0dae54
0d2802  calls 0x0d3c3a
0d2806  calls 0x0c97f2
0d280a  calls 0x0c922a
0d280e  calls 0x0c7d9a
0d2812  calls 0x0a03b4
0d2816  calls 0x0d0008
0d281a  bset 0xfd32.0x3
0d281c  calls 0x0d5dee
0d2820  rets
*/
