// thr_pid_rate_sel_5ms @ 09b89e  (48 bytes)

/* 5 ms (task 0x1D 0d27b4): selects 5 ms vs 10 ms ETC PID rate via hysteresis on v_rpm_u8 0xE2C0 vs
   c_thr_pid_10ms_rpm 0xF1C87 (255=always 5 ms stock) -> 0xFD0E.5, toggles phase bit 0xFD0E.6 */

void thr_pid_rate_sel_5ms(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  bVar1 = v_rpm_u8;
  if (c_thr_pid_10ms_rpm < bVar1) {
    uVar2 = v_thr_misf_flags;
    v_thr_misf_flags = uVar2 | 0x20;
  }
  else if ((c_thr_pid_10ms_hyst <= c_thr_pid_10ms_rpm) &&
          (bVar1 = v_rpm_u8,
          (short)(ushort)bVar1 < (short)((ushort)c_thr_pid_10ms_rpm - (ushort)c_thr_pid_10ms_hyst)))
  {
    uVar2 = v_thr_misf_flags;
    v_thr_misf_flags = uVar2 & 0xffdf;
  }
  uVar2 = v_thr_misf_flags;
  uVar3 = v_thr_misf_flags;
  v_thr_misf_flags = uVar3 & 0xffbf | ((uVar2 & 0x40) >> 6 ^ 1) << 6;
  return;
}


/* ---- disassembly ----
09b89e  movb RL4,0xe2c0
09b8a2  cmpb RL4,0x1c87
09b8a6  jmpr cc_ULE,0x09b8ac
09b8a8  bset 0xfd0e.0x5
09b8aa  jmpr cc_UC,0x09b8c8
09b8ac  LAB_09b8ac: movb RL4,0x1c87
09b8b0  cmpb RL4,0x1c88
09b8b4  jmpr cc_C,0x09b8c8
09b8b6  movbz r4,RL4
09b8b8  movbz r5,0x1c88
09b8bc  sub r4,r5
09b8be  movbz r5,0xe2c0
09b8c2  cmp r5,r4
09b8c4  jmpr cc_SGE,0x09b8c8
09b8c6  bclr 0xfd0e.0x5
09b8c8  LAB_09b8c8: bxor 0xfd0e.0x6,0xfd1e.0x0
09b8cc  rets
*/
