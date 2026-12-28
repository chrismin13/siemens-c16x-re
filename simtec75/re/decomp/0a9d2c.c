// cool_temp_rat_start @ 0a9d2c  (48 bytes)

/* called by eng_state_machine 0d997c at start: if start ECT 0xCB57 in (70393,70391) and IAT > 703b8
   arms FD20.7 and clears CC62/CC64, else sets FD20.9 (abort/not run) */

void cool_temp_rat_start(void)

{
  if (((c_rat_ects_min < v_ect_start) && (v_ect_start < c_rat_ects_max)) && (c_rat_iat_min < v_iat))
  {
    if ((v_mon_faults_a & 0x80) == 0) {
      DAT_00cc62 = 0;
      DAT_00cc64 = 0;
      v_mon_faults_a = v_mon_faults_a & 0xfbff | 0x80;
      return;
    }
  }
  else {
    v_mon_faults_a = v_mon_faults_a | 0x200;
  }
  return;
}


/* ---- disassembly ----
0a9d2c  movb RL1,0xcb57
0a9d30  cmpb RL1,0x393
0a9d34  jmpr cc_ULE,0x0a9d58
0a9d36  cmpb RL1,0x391
0a9d3a  jmpr cc_NC,0x0a9d58
0a9d3c  movb RL2,0xcb4f
0a9d40  cmpb RL2,0x3b8
0a9d44  jmpr cc_ULE,0x0a9d58
0a9d46  jb 0xfd20.0x7,0x0a9d5a
0a9d4a  bset 0xfd20.0x7
0a9d4c  mov 0xcc62,0xff1c
0a9d50  mov 0xcc64,0xff1c
0a9d54  bclr 0xfd20.0xa
0a9d56  rets
0a9d58  LAB_0a9d58: bset 0xfd20.0x9
0a9d5a  LAB_0a9d5a: rets
*/
