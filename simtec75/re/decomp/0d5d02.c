// fuel_seg_task_16 @ 0d5d02  (54 bytes)

/* Fuel work at every ignition event (task 0x16): after-start, warm-up, full-load and wall-film
   terms (0d655a), the drive's rpm and load range for the scan tool (0c9210 with 0xE33C), counts
   down the cold-start hold of the fuel-cut offset 0xE73E when no fuel cut is running, counts engine
   revolutions in 0xE6E4:E6E6 (+1 every second event with the ignition on; not an injector time, as
   the older text said), then drv_clutch_soft_detect 0b2c5e */

void fuel_seg_task_16(void)

{
  bool bVar1;
  
  fuel_after_start_enrich();
  obd_env_update(0xe33c);
  if (((v_eng_flags & 0x20) == 0) && (v_fc_cold_hold != 0)) {
    v_fc_cold_hold = v_fc_cold_hold + -1;
  }
  if ((DAT_00fd7a & 0x100) == 0) {
    DAT_00fd7a = DAT_00fd7a | 0x100;
  }
  else if ((v_pwr_flags & 0x800) != 0) {
    bVar1 = v_ols_rev_cnt_lo != -1;
    v_ols_rev_cnt_lo = v_ols_rev_cnt_lo + 1;
    DAT_00e6e6 = (DAT_00e6e6 + 1) - (ushort)bVar1;
    DAT_00fd7a = DAT_00fd7a & 0xfeff;
  }
  drv_clutch_soft_detect();
  return;
}


/* ---- disassembly ----
0d5d02  calls 0x0d655a
0d5d06  mov r12,#0xe33c
0d5d0a  calls 0x0c9210
0d5d0e  jb 0xfdbe.0x5,0x0d5d1c
0d5d12  mov r12,0xe73e
0d5d16  jmpr cc_EQ,0x0d5d1c
0d5d18  add 0xe73e,0xff1e
0d5d1c  LAB_0d5d1c: jnb 0xfd7a.0x8,0x0d5d30
0d5d20  jnb 0xfd8a.0xb,0x0d5d32
0d5d24  sub 0xe6e4,0xff1e
0d5d28  subc 0xe6e6,0xff1e
0d5d2c  bclr 0xfd7a.0x8
0d5d2e  jmpr cc_UC,0x0d5d32
0d5d30  LAB_0d5d30: bset 0xfd7a.0x8
0d5d32  LAB_0d5d32: calls 0x0b2c5e
0d5d36  rets
*/
