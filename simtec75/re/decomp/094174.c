// io_adc_mux_step @ 094174  (116 bytes)

/* 10 ms (direct call from scheduler): store ADC ch0 (0xF9CA) as sample of current external-mux
   input v_adc_mux[v_adc_mux_idx], advance mux index 0..7 and write select bits0-2 of v_ext_latch to
   latch 0xA000 (each mux input sampled every 80 ms) */

void io_adc_mux_step(void)

{
  byte bVar1;
  
  (&v_adc_mux)[v_adc_mux_idx] = DAT_00f9ca & 0x3ff;
  bVar1 = v_adc_mux_idx + 1;
  v_adc_mux_idx = bVar1 & 7;
  if ((bVar1 & 1) == 0) {
    v_ext_latch = v_ext_latch & 0xfffe;
  }
  else {
    v_ext_latch = v_ext_latch | 1;
  }
  __atomic(3);
  if ((bVar1 & 2) == 0) {
    v_ext_latch = v_ext_latch & 0xfffd;
  }
  else {
    v_ext_latch = v_ext_latch | 2;
  }
  __atomic(3);
  if ((bVar1 & 4) == 0) {
    v_ext_latch = v_ext_latch & 0xfffb;
  }
  else {
    v_ext_latch = v_ext_latch | 4;
  }
  __atomic(3);
  DAT_00a000 = v_ext_latch;
  return;
}


/* ---- disassembly ----
094174  mov r12,0xf9ca
094178  and r12,#0x3ff
09417c  movbz r13,0xced6
094180  shl r13,#0x1
094182  mov [r13+#0xf992],r12
094186  movb RL1,0xced6
09418a  addb RL1,#0x1
09418c  andb RL1,#0x7
09418e  movb 0xced6,RL1
094192  movb RL1,0xced6
094196  jnb r1.0x0,0x09419e
09419a  bset 0xfd06.0x0
09419c  jmpr cc_UC,0x0941a0
09419e  LAB_09419e: bclr 0xfd06.0x0
0941a0  LAB_0941a0: atomic #0x3
0941a2  mov r12,0xfd06
0941a6  extp 0x2, #0x1
0941aa  mov 0x2000,r12
0941ae  movb RL1,0xced6
0941b2  jnb r1.0x1,0x0941ba
0941b6  bset 0xfd06.0x1
0941b8  jmpr cc_UC,0x0941bc
0941ba  LAB_0941ba: bclr 0xfd06.0x1
0941bc  LAB_0941bc: atomic #0x3
0941be  mov r12,0xfd06
0941c2  extp 0x2, #0x1
0941c6  mov 0x2000,r12
0941ca  movb RL1,0xced6
0941ce  jnb r1.0x2,0x0941d6
0941d2  bset 0xfd06.0x2
0941d4  jmpr cc_UC,0x0941d8
0941d6  LAB_0941d6: bclr 0xfd06.0x2
0941d8  LAB_0941d8: atomic #0x3
0941da  mov r12,0xfd06
0941de  extp 0x2, #0x1
0941e2  mov 0x2000,r12
0941e6  rets
*/
