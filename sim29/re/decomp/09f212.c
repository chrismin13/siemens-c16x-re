// air_baro_drift_tmr17_cb @ 09f212  (68 bytes)

/* 100 ms soft-timer 17 callback (0xF828): steps estimated baro 0xC8EE up/down by c_baro_drift_step
   (0xF180C=1) within 0xF1802..0xF1800 and clears 0xFD1C.3 */

void air_baro_drift_tmr17_cb(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  if (c_baro_map_start_en == '\0') {
    uVar2 = v_air_baro_raw;
    uVar2 = lib_add_sat_u16(uVar2,DAT_0f180c);
  }
  else {
    uVar2 = v_air_baro_raw;
    uVar2 = lib_sub_sat_u16(uVar2,DAT_0f180c);
  }
  uVar2 = lib_clamp_u16(uVar2,c_baro_min,c_baro_max);
  v_air_baro_raw = uVar2;
  DAT_00c8f0 = uVar2;
  uVar1 = v_baro_hist_flags;
  v_baro_hist_flags = uVar1 & 0xfff7;
  return;
}


/* ---- disassembly ----
09f212  mov [-r0],r9
09f214  movb RL4,0x228e
09f218  cmpb RL4,#0x0
09f21a  jmpr cc_EQ,0x09f22c
09f21c  mov r12,0xc8ee
09f220  mov r13,0x180c
09f224  calls 0x09909e
09f228  mov r9,r4
09f22a  jmpr cc_UC,0x09f23a
09f22c  LAB_09f22c: mov r12,0xc8ee
09f230  mov r13,0x180c
09f234  calls 0x09854e
09f238  mov r9,r4
09f23a  LAB_09f23a: mov r12,r9
09f23c  mov r13,0x1802
09f240  mov r14,0x1800
09f244  calls 0x098a20
09f248  mov 0xc8ee,r4
09f24c  mov 0xc8f0,r4
09f250  bclr 0xfd1c.0x3
09f252  mov r9,[r0+]
09f254  rets
*/
