// io_adc_mux_step @ 0e3126  (102 bytes)

/* 5 ms external 8:1 analog mux step (direct call from 099376): stores ADC ch6 (0xD4EC&0x3FF) into
   v_adc_mux[seq[idx]], advances v_adc_mux_idx (0xF928) through prog_adc_mux_seq (0x902C0, 0x80
   term), updates P3.12/P3.4/P2.8 (40 ms/ch; S75 094174) */

void io_adc_mux_step(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  
  bVar1 = v_adc_mux_idx;
  uVar2 = DAT_00d4ec;
  (&v_adc_mux)[*(byte *)((uint3)bVar1 + 0x902c0)] = uVar2 & 0x3ff;
  cVar3 = v_adc_mux_idx;
  v_adc_mux_idx = cVar3 + '\x01';
  bVar1 = v_adc_mux_idx;
  if (*(char *)((uint3)bVar1 + 0x902c0) == -0x80) {
    v_adc_mux_idx = 0;
  }
  bVar1 = v_adc_mux_idx;
  bVar1 = *(byte *)((uint3)bVar1 + 0x902c0);
  if ((bVar1 & 1) == 0) {
    uVar2 = P3;
    P3 = uVar2 & 0xefff;
  }
  else {
    uVar2 = P3;
    P3 = uVar2 | 0x1000;
  }
  if ((bVar1 & 2) == 0) {
    uVar2 = P3;
    P3 = uVar2 & 0xffef;
  }
  else {
    uVar2 = P3;
    P3 = uVar2 | 0x10;
  }
  if ((bVar1 & 4) != 0) {
    uVar2 = P2;
    P2 = uVar2 | 0x100;
    return;
  }
  uVar2 = P2;
  P2 = uVar2 & 0xfeff;
  return;
}


/* ---- disassembly ----
0e3126  movbz r4,0xf928
0e312a  movb RL5,[r4+#0x42c0]
0e312e  movbz r12,RL5
0e3130  mov r4,0xd4ec
0e3134  and r4,#0x3ff
0e3138  mov r5,r12
0e313a  shl r5,#0x1
0e313c  mov [r5+#0xf914],r4
0e3140  subb 0xf928,0xff1e
0e3144  movbz r4,0xf928
0e3148  movb RL5,[r4+#0x42c0]
0e314c  cmpb RL5,#0x80
0e3150  jmpr cc_NE,0x0e3156
0e3152  movb 0xf928,0xff1c
0e3156  LAB_0e3156: movbz r4,0xf928
0e315a  movb RL5,[r4+#0x42c0]
0e315e  movbz r12,RL5
0e3160  mov r4,#0x1
0e3162  and r4,r12
0e3164  cmp r4,#0x0
0e3166  jmpr cc_EQ,0x0e316c
0e3168  bset 0xffc4.0xc
0e316a  jmpr cc_UC,0x0e316e
0e316c  LAB_0e316c: bclr 0xffc4.0xc
0e316e  LAB_0e316e: mov r4,#0x2
0e3170  and r4,r12
0e3172  cmp r4,#0x0
0e3174  jmpr cc_EQ,0x0e317a
0e3176  bset 0xffc4.0x4
0e3178  jmpr cc_UC,0x0e317c
0e317a  LAB_0e317a: bclr 0xffc4.0x4
0e317c  LAB_0e317c: mov r4,#0x4
0e317e  and r4,r12
0e3180  cmp r4,#0x0
0e3182  jmpr cc_EQ,0x0e3188
0e3184  bset 0xffc0.0x8
0e3186  rets
0e3188  LAB_0e3188: bclr 0xffc0.0x8
0e318a  rets
*/
