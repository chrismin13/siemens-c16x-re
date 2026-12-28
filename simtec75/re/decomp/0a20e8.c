// io_isr_pwm @ 0a20e8  (142 bytes)

/* Interrupt of the hardware PWM unit: takes over new length and period for the exhaust cam valve
   (channel 0, 0xF944/0xF946) and the intake cam valve (channel 2, 0xF932/0xF934) exactly at the end
   of a cycle, and for the throttle motor (channel 3) the direction 0xCD3E */

void io_isr_pwm(void)

{
  ushort uVar1;
  
  uVar1 = PWMCON0;
  if (((PWMCON0 & 0x1000) != 0) && (uVar1 = PWMCON0 & 0xefff, DAT_00cdde != '\0')) {
    PT0 = 0;
    DAT_00fe38 = DAT_00f946;
    PW0 = DAT_00f944;
    DAT_00cdde = '\0';
    uVar1 = PWMCON0 & 0xefee | (DAT_00cddf & 1) << 4 | 1;
  }
  PWMCON0 = uVar1;
  uVar1 = PWMCON0;
  if (((PWMCON0 & 0x4000) != 0) && (uVar1 = PWMCON0 & 0xbfff, DAT_00cdd9 != '\0')) {
    PT2 = 0;
    DAT_00fe3c = DAT_00f934;
    PW2 = DAT_00f932;
    DAT_00cdd9 = '\0';
    uVar1 = PWMCON0 & 0xbfbb | (DAT_00cdda & 1) << 6 | 4;
  }
  PWMCON0 = uVar1;
  if ((PWMCON0 & 0x8000) != 0) {
    uVar1 = (v_crk_flags & 2) >> 1 ^ 1;
    v_crk_flags = v_crk_flags & 0xfffd | uVar1 << 1;
    if (uVar1 != 0) {
      v_sched_evt_overrun =
           v_sched_evt_overrun & 0x7fff | (v_sched_evt_overrun | v_sched_evt_pend) & 0x8000;
      v_sched_evt_pend = v_sched_evt_pend & 0x7fff | v_sched_evt_enable & 0x8000;
    }
    uVar1 = (ushort)DAT_00cd3e;
    v_ext_latch = v_ext_latch & 0xefff | (uVar1 & 1) << 0xc;
    DAT_00a000 = (undefined1 *)(uVar1 - 2);
    *(undefined2 *)(uVar1 - 2) = 0xf34a;
    PWMCON0 = PWMCON0 & 0x7fff;
  }
  return;
}


/* ---- disassembly ----
0a20e8  scxt 0xfe10,#0xf34a
0a20ec  nop
0a20ee  jnb 0xff30.0xc,0x0a2118
0a20f2  bclr 0xff30.0xc
0a20f4  movbz r0,0xcdde
0a20f8  jmpr cc_EQ,0x0a2118
0a20fa  bclr 0xff30.0x0
0a20fc  movbz r0,0xcddf
0a2100  bmov 0xff30.0x4,r0.0x0
0a2104  extr #0x2
0a2106  mov 0xf030,0xff1c
0a210a  mov 0xfe38,0xf946
0a210e  mov 0xfe30,0xf944
0a2112  movb 0xcdde,0xff1c
0a2116  bset 0xff30.0x0
0a2118  LAB_0a2118: jnb 0xff30.0xe,0x0a2142
0a211c  bclr 0xff30.0xe
0a211e  movbz r0,0xcdd9
0a2122  jmpr cc_EQ,0x0a2142
0a2124  bclr 0xff30.0x2
0a2126  movbz r0,0xcdda
0a212a  bmov 0xff30.0x6,r0.0x0
0a212e  extr #0x2
0a2130  mov 0xf034,0xff1c
0a2134  mov 0xfe3c,0xf934
0a2138  mov 0xfe34,0xf932
0a213c  movb 0xcdd9,0xff1c
0a2140  bset 0xff30.0x2
0a2142  LAB_0a2142: jnb 0xff30.0xf,0x0a2172
0a2146  bxor 0xfd8c.0x1,0xfd1e.0x0
0a214a  jnb 0xfd8c.0x1,0x0a2156
0a214e  bor 0xfdf8.0xf,0xfdf4.0xf
0a2152  bmov 0xfdf4.0xf,0xfdf6.0xf
0a2156  LAB_0a2156: movbz r0,0xcd3e
0a215a  bmov 0xfd06.0xc,r0.0x0
0a215e  extp 0x2, #0x4
0a2162  scxt 0xfe10,#0xfd06
0a2166  nop
0a2168  mov 0x2000,r0
0a216c  pop 0xfe10
0a216e  nop
0a2170  bclr 0xff30.0xf
0a2172  LAB_0a2172: pop 0xfe10
0a2174  reti
*/
