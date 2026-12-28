// evap_trim_stable @ 0acb40  (34 bytes)

/* sets 0xFD28.4 when |0xF468 - 0xD09E| < cal threshold (~3.91%) */

void evap_trim_stable(void)

{
  ushort uVar1;
  
  uVar1 = lib_absdiff_s16(v_lam_stft_avg,DAT_00d09e);
  if (uVar1 < c_evap_trim_stable_band) {
    v_mon_faults_c = v_mon_faults_c | 0x10;
  }
  else {
    v_mon_faults_c = v_mon_faults_c & 0xffef;
  }
  DAT_00d09e = v_lam_stft_avg;
  return;
}


/* ---- disassembly ----
0acb40  mov r12,0xf468
0acb44  mov r13,0xd09e
0acb48  calls 0x0a4ebe
0acb4c  cmp r4,0x5ec
0acb50  jmpr cc_NC,0x0acb56
0acb52  bset 0xfd28.0x4
0acb54  jmpr cc_UC,0x0acb58
0acb56  LAB_0acb56: bclr 0xfd28.0x4
0acb58  LAB_0acb58: mov r12,0xf468
0acb5c  mov 0xd09e,r12
0acb60  rets
*/
