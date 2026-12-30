// obd_task_1s_group @ 0b039e  (52 bytes)

/* 1 s Q3 task (0x43): calls warmup eval (0afc66), MIL/distance timers (0b2226), stub 0b15aa, hist
   clear chk (0aff10) & cal-triggered full DTC clear (0xF2239) */

void obd_task_1s_group(void)

{
  ushort uVar1;
  
  obd_warmup_cyc_eval_1s();
  obd_timers_dist_1s();
  obd_hook_stub_0b15aa();
  obd_hist_clr_cal_chk();
  if ((DAT_0f2239 != '\0') && (uVar1 = v_mon_reaction_flags, (uVar1 & 0x8000) == 0)) {
    obd_dtc_clear_id_or_all(0xffff);
    uVar1 = v_mon_reaction_flags;
    v_mon_reaction_flags = uVar1 | 0x8000;
    return;
  }
  if (DAT_0f2239 == '\0') {
    uVar1 = v_mon_reaction_flags;
    v_mon_reaction_flags = uVar1 & 0x7fff;
  }
  return;
}


/* ---- disassembly ----
0b039e  calls 0x0afc66
0b03a2  calls 0x0b2226
0b03a6  calls 0x0b15aa
0b03aa  calls 0x0aff10
0b03ae  movb RL4,0x2239
0b03b2  cmpb RL4,#0x0
0b03b4  jmpr cc_EQ,0x0b03c6
0b03b6  jb 0xfd34.0xf,0x0b03c6
0b03ba  mov r12,#0xffff
0b03be  calls 0x0b03dc
0b03c2  bset 0xfd34.0xf
0b03c4  rets
0b03c6  LAB_0b03c6: movb RL4,0x2239
0b03ca  cmpb RL4,#0x0
0b03cc  jmpr cc_NE,0x0b03d0
0b03ce  bclr 0xfd34.0xf
0b03d0  LAB_0b03d0: rets
*/
