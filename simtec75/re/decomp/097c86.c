// io_pwm_init @ 097c86  (496 bytes)

/* Starts all pulsed outputs. P7.0 and P7.2: 200 Hz for the two cam oil valves (duty F944 and F932,
   0c0000). P7.3: 400 Hz throttle motor (duty from 0acb62, direction in latch bit 12), and every
   second period gives the 5 ms event FDF6.15. P7.5 by CC29: 50 ms purge valve (F71E, F720; 0ac646).
   P8.0 by CC16: 10 ms thermostat heater (F722, F724; 0b559c). CC8: 100 ms for the lambda heaters,
   latch bits 8 (front) and 10 (rear), high = off. P8.1 by CC17: 100 ms variable-speed fan, only
   with FD76.9, so not on this car. Called at start (09796c) and after a memory write (0b2190,
   0b7faa) */

undefined2 io_pwm_init(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  CC3IC = 0x4c;
  DAT_00cddc = 1;
  PT2 = 0;
  DAT_00fe3c = 0x752;
  DAT_00f936 = 200;
  DAT_00f934 = 0x752;
  PW2 = (short)((uint)(PP2 + 1) * 0x8000 >> 0x10);
  DAT_00cdd9 = 0;
  DAT_00cde1 = 1;
  PT0 = 0;
  DAT_00fe38 = 0x752;
  DAT_00f948 = 200;
  DAT_00f946 = 0x752;
  PW0 = (short)((uint)(PP0 + 1) * 0x8000 >> 0x10);
  DAT_00cdde = 0;
  DAT_00f71e = 0x249f;
  DAT_00f720 = 0;
  CC29 = T8 + 0x249f;
  __atomic(1);
  CCM7 = CCM7 & 0xff2f | 0xf0;
  CC29IC = 0x50;
  CC16IC = 0;
  DAT_00f722 = 0x753;
  DAT_00f724 = 0;
  CC16 = T8 + 0x753;
  __atomic(1);
  T2IC = 0x47;
  v_sched_evt_enable = v_sched_evt_enable | 0x8000;
  P7 = P7 & 0xfff2 | 0x20;
  DP7 = DP7 & 0xffd2 | 0x2d;
  PT3 = 0;
  DAT_00fe3e = PP3;
  DAT_00cd3e = 1;
  __atomic(3);
  PW3 = 0;
  PWMCON0 = PWMCON0 & 0xff7f | 0xd5d;
  PWMCON1 = PWMCON1 | 0xd;
  __atomic(3);
  DAT_00fdc8 = DAT_00fdc8 & 0xfaff | 0x1000;
  v_ext_latch = v_ext_latch | 0x1500;
  __atomic(3);
  DAT_00a000 = v_ext_latch;
  CC8IC = 0x4d;
  __atomic(1);
  CCM2 = CCM2 & 0xfff1 | 0xf;
  uVar1 = CCM4 & 0xfff2 | 0xf;
  uVar2 = P8 | 1;
  uVar3 = DP8 & 0xfffe | 1;
  if ((DAT_00fd76 & 0x200) != 0) {
    CC17IC = 0;
    DAT_00f726 = 0x493e;
    DAT_00f728 = 0;
    CC17 = T8 + 0x493e;
    __atomic(1);
    T3IC = 0x51;
    uVar1 = CCM4 & 0xff22 | 0xff;
    uVar2 = P8 | 3;
    uVar3 = DP8 & 0xfffc | 3;
  }
  DP8 = uVar3;
  P8 = uVar2;
  CCM4 = uVar1;
  return 0;
}


/* ---- disassembly ----
097c86  mov [-r0],r8
097c88  extr #0x1
097c8a  mov 0xff7e,#0x4c
097c8e  mov r12,#0x8000
097c92  mov r8,#0xc8
097c96  movb RL1,#0x1
097c98  movb 0xcddc,RL1
097c9c  extr #0x1
097c9e  bclr 0xffd2.0x2
097ca0  bclr 0xffd0.0x2
097ca2  bset 0xffd2.0x2
097ca4  extr #0x2
097ca6  mov 0xf034,#0x0
097caa  mov 0xfe3c,#0x752
097cae  bset 0xff30.0x6
097cb0  mov r13,0xf03c
097cb4  add r13,#0x1
097cb6  mulu r13,r12
097cb8  mov r13,0xfe0c
097cbc  mov r14,0xff1c
097cc0  mov 0xfe34,r13
097cc4  mov 0xf936,r8
097cc8  extr #0x1
097cca  mov 0xf934,0xfe3c
097cce  mov 0xfe34,0xfe34
097cd2  movb 0xcdd9,0xff1c
097cd6  or 0xff30,#0x404
097cda  or 0xff32,#0x4
097cde  movb 0xcde1,RL1
097ce2  extr #0x1
097ce4  bclr 0xffd2.0x0
097ce6  bclr 0xffd0.0x0
097ce8  bset 0xffd2.0x0
097cea  extr #0x2
097cec  mov 0xf030,#0x0
097cf0  mov 0xfe38,#0x752
097cf4  bset 0xff30.0x4
097cf6  mov r14,0xf038
097cfa  caseD_3: add r14,#0x1
097cfc  mulu r14,r12
097cfe  mov r14,0xfe0c
097d02  mov r15,0xff1c
097d06  mov 0xfe30,r14
097d0a  mov 0xf948,r8
097d0e  extr #0x1
097d10  mov 0xf946,0xfe38
097d14  mov 0xfe30,0xfe30
097d18  movb 0xcdde,0xff1c
097d1c  or 0xff30,#0x101
097d20  or 0xff32,#0x1
097d24  extr #0x2
097d26  mov 0xf184,#0x0
097d2a  bclr 0xffd2.0x5
097d2c  bset 0xffd0.0x5
097d2e  bset 0xffd2.0x5
097d30  mov r13,#0x249f
097d34  mov 0xf71e,r13
097d38  mov r15,0xf71e
097d3c  mov r3,#0x0
097d3e  mulu r15,r3
097d40  mov r2,0xfe0c
097d44  mov r15,r2
097d46  mov r2,0xff1c
097d4a  mov 0xf720,r15
097d4e  mov r14,0xf71e
097d52  sub r14,0xf720
097d56  add r14,0xf052
097d5a  mov 0xfe7a,r14
097d5e  atomic #0x1
097d60  bfldl 0xff28,#0xd0,#0xf0
097d64  extr #0x3
097d66  mov 0xf184,#0x50
097d6a  mov 0xf160,#0x0
097d6e  bclr 0xffd6.0x0
097d70  bset 0xffd4.0x0
097d72  bset 0xffd6.0x0
097d74  mov r14,#0x753
097d78  mov 0xf722,r14
097d7c  mov r2,0xf722
097d80  mulu r2,r3
097d82  mov r2,0xfe0c
097d86  mov r4,0xff1c
097d8a  mov 0xf724,r2
097d8e  mov r15,0xf722
097d92  sub r15,0xf724
097d96  add r15,0xf052
097d9a  mov 0xfe60,r15
097d9e  atomic #0x1
097da0  bfldl 0xff22,#0xd,#0xf
097da4  extr #0x1
097da6  mov 0xff60,#0x47
097daa  bset 0xfdf6.0xf
097dac  extr #0x1
097dae  bclr 0xffd2.0x3
097db0  bclr 0xffd0.0x3
097db2  bset 0xffd2.0x3
097db4  extr #0x2
097db6  mov 0xf036,#0x0
097dba  mov 0xfe3e,#0xea5f
097dbe  bclr 0xff30.0x7
097dc0  extr #0x1
097dc2  mov 0xfe3e,0xf03e
097dc6  mov r15,0xf03e
097dca  add r15,#0x1
097dcc  mulu r15,r3
097dce  mov r4,0xfe0c
097dd2  mov r15,r4
097dd4  mov r4,0xff1c
097dd8  mov 0xfe36,r15
097ddc  movb 0xcd3e,RL1
097de0  bset 0xfdc8.0xc
097de2  bset 0xfd06.0xc
097de4  atomic #0x3
097de6  mov r2,0xfd06
097dea  extp 0x2, #0x1
097dee  mov 0x2000,r2
097df2  mov 0xfe36,0xfe36
097df6  or 0xff30,#0x808
097dfa  or 0xff32,#0x8
097dfe  bclr 0xfdc8.0x8
097e00  bset 0xfd06.0x8
097e02  atomic #0x3
097e04  mov r2,0xfd06
097e08  extp 0x2, #0x1
097e0c  mov 0x2000,r2
097e10  bclr 0xfdc8.0xa
097e12  bset 0xfd06.0xa
097e14  atomic #0x3
097e16  mov r2,0xfd06
097e1a  extp 0x2, #0x1
097e1e  mov 0x2000,r2
097e22  mov 0xff88,#0x4d
097e26  atomic #0x1
097e28  bfldl 0xff56,#0xe,#0xf
097e2c  jnb 0xfd76.0x9,0x097e72
097e30  extr #0x2
097e32  mov 0xf162,#0x0
097e36  bclr 0xffd6.0x1
097e38  bset 0xffd4.0x1
097e3a  bset 0xffd6.0x1
097e3c  mov r2,#0x493e
097e40  mov 0xf726,r2
097e44  mov r4,0xf726
097e48  mulu r4,r3
097e4a  mov r4,0xfe0c
097e4e  mov r5,0xff1c
097e52  mov 0xf728,r4
097e56  mov r15,0xf726
097e5a  sub r15,0xf728
097e5e  add r15,0xf052
097e62  mov 0xfe62,r15
097e66  atomic #0x1
097e68  bfldl 0xff22,#0xd0,#0xf0
097e6c  extr #0x1
097e6e  mov 0xff62,#0x51
097e72  LAB_097e72: mov r8,[r0+]
097e74  rets
*/
