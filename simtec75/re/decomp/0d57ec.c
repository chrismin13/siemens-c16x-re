// air_intake_switch_task @ 0d57ec  (38 bytes)

/* 100 ms intake flap task: once both flap counters (CA85, CA8C) and blend timers (E0D8, E0CA) are 0
   it clears the interlocks FD7A.3/.4, so only one flap switches at a time; then runs flap A 0d6a18
   and flap B 0d574a */

void air_intake_switch_task(short param_1,short param_2)

{
  if ((((v_air_swirl_deb == '\0') && (v_air_vis_deb == '\0')) &&
      (param_1 = DAT_00e0d8, DAT_00e0d8 == 0)) && (param_2 = DAT_00e0ca, DAT_00e0ca == 0)) {
    DAT_00fd7a = DAT_00fd7a & 0xffe7;
  }
  air_runner_switch(param_1,param_2);
  air_intake_switch();
  return;
}


/* ---- disassembly ----
0d57ec  movb RL1,0xca85
0d57f0  jmpr cc_NE,0x0d5808
0d57f2  movb RL2,0xca8c
0d57f6  jmpr cc_NE,0x0d5808
0d57f8  mov r12,0xe0d8
0d57fc  jmpr cc_NE,0x0d5808
0d57fe  mov r13,0xe0ca
0d5802  jmpr cc_NE,0x0d5808
0d5804  bclr 0xfd7a.0x4
0d5806  bclr 0xfd7a.0x3
0d5808  LAB_0d5808: calls 0x0d6a18
0d580c  calls 0x0d574a
0d5810  rets
*/
