// obd_counters_reset_all @ 0b2048  (114 bytes)

/* Reset all OBD-II time/distance/warmup counters (0xC818, 0xC816, 0xC7FE..0xC804, 0xC3E5..0xC3E8)
   and snapshot odometer via 0x0DF670 */

void obd_counters_reset_all(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  
  v_obd_time_clr_min = 0;
  DAT_00c3e9 = 0;
  v_obd_time_mil_min = 0;
  DAT_00c825 = 0;
  DAT_00c824 = 0;
  DAT_00c804 = 0;
  DAT_00c802 = 0;
  v_obd_dist_since_clr = 0;
  v_obd_dist_mil = 0;
  uVar1 = v_odo_total_lo;
  uVar1 = v_odo_total_hi;
  uVar3 = lib_rt_div_u32();
  uVar2 = (undefined2)((uint)uVar3 >> 0x10);
  uVar1 = (undefined2)uVar3;
  DAT_00c826 = uVar1;
  DAT_00c828 = uVar2;
  DAT_00c812 = uVar1;
  DAT_00c814 = uVar2;
  DAT_00c80e = uVar1;
  DAT_00c810 = uVar2;
  DAT_00c80a = uVar1;
  DAT_00c80c = uVar2;
  DAT_00c806 = uVar1;
  DAT_00c808 = uVar2;
  v_obd_warmup_cycles = 0;
  DAT_00c3e7 = c_obd_aging_cycles;
  DAT_00c3e6 = c_obd_aging_cycles;
  v_obd_mil_warmup_cnt = c_obd_aging_cycles;
  return;
}


/* ---- disassembly ----
0b2048  mov 0xc818,0xff1c
0b204c  movb 0xc3e9,0xff1c
0b2050  mov 0xc816,0xff1c
0b2054  movb 0xc825,0xff1c
0b2058  movb 0xc824,0xff1c
0b205c  mov 0xc804,0xff1c
0b2060  mov 0xc802,0xff1c
0b2064  mov 0xc800,0xff1c
0b2068  mov 0xc7fe,0xff1c
0b206c  mov r4,0xc2b8
0b2070  mov r5,0xc2ba
0b2074  mov r10,#0xa
0b2076  mov r11,#0x0
0b2078  calls 0x0df670
0b207c  mov 0xc826,r4
0b2080  mov 0xc828,r5
0b2084  mov 0xc812,r4
0b2088  mov 0xc814,r5
0b208c  mov 0xc80e,r4
0b2090  mov 0xc810,r5
0b2094  mov 0xc80a,r4
0b2098  mov 0xc80c,r5
0b209c  mov 0xc806,r4
0b20a0  mov 0xc808,r5
0b20a4  movb 0xc3e8,0xff1c
0b20a8  movb RL4,0x190f
0b20ac  movb 0xc3e7,RL4
0b20b0  movb 0xc3e6,RL4
0b20b4  movb 0xc3e5,RL4
0b20b8  rets
*/
