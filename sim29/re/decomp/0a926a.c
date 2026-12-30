// evap_ect_en_100ms @ 0a926a  (26 bytes)

/* 100 ms (task 0x32 0d2a3e): latches EVAP warm-engine enable 0xFD28.3 once running without ECT
   fault (0xFD74.11==0) and ECT 0xE30E > c_evap_ect_en_min 0xF1F4E (60.0 C) */

void evap_ect_en_100ms(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = v_eng_state_flags;
  if (((((uVar2 & 0x100) == 0) && (uVar2 = v_eng_state_flags, (uVar2 & 0x200) == 0)) &&
      (uVar2 = DAT_00fd74, (uVar2 & 0x800) == 0)) && (bVar1 = v_ect, c_evap_ect_en_min < bVar1)) {
    uVar2 = v_fan_evap_flags_fd28;
    v_fan_evap_flags_fd28 = uVar2 | 8;
  }
  return;
}


/* ---- disassembly ----
0a926a  jb 0xfd30.0x8,0x0a9282
0a926e  jb 0xfd30.0x9,0x0a9282
0a9272  jb 0xfd74.0xb,0x0a9282
0a9276  movb RL4,0xe30e
0a927a  cmpb RL4,0x1f4e
0a927e  jmpr cc_ULE,0x0a9282
0a9280  bset 0xfd28.0x3
0a9282  LAB_0a9282: rets
*/
