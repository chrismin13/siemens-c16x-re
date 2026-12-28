// tq_fan_load @ 0d3108  (46 bytes)

/* radiator fan load torque 0xE632 = step map 0x92554(fan stage 0xC805) - 0x8000: 0 / -124 / -278
   (stage 0 / 1 / 2+), rate limit cal 0x705F6 = 160 per 100 ms; 0 with the engine stopped */

void tq_fan_load(void)

{
  short sVar1;
  
  if ((v_eng_flags & 1) != 0) {
    v_tq_fan_load = 0;
    return;
  }
  sVar1 = lib_step1d_u16_x8(0xa554,v_fan_stage);
  v_tq_fan_load = lib_ratelim_s16(sVar1 + -0x8000,v_tq_fan_load,c_tq_fan_rate);
  return;
}


/* ---- disassembly ----
0d3108  jb 0xfdbe.0x0,0x0d3130
0d310c  mov r12,#0xa554
0d3110  movbz r13,0xc805
0d3114  calls 0x0a404a
0d3118  mov r12,r4
0d311a  add r12,#0x8000
0d311e  mov r13,0xe632
0d3122  mov r14,0x5f6
0d3126  calls 0x0a4800
0d312a  mov 0xe632,r4
0d312e  rets
0d3130  LAB_0d3130: mov 0xe632,0xff1c
0d3134  rets
*/
