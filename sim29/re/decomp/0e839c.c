// io_pwm_init @ 0e839c  (512 bytes)

/* Init all HW & soft-PWM outputs: CC30 (P7.6), PW1 (P7.1 Smart Charge ALT_COM), CC21 (P8.5 EVAP
   purge), CC19 (P8.3 cooling fan 100 Hz / 10 ms), PW2/PW3 (P7.2/P7.3 300 Hz Ti-VCT cam valves), PW0
   via io_thr_pwm_init 0e6fc2 (500 Hz ETC throttle), CC18/CC23 (P8.2/P8.7 8 Hz / 125 ms O2 heaters),
   CC3IC */

void io_pwm_init(void)

{
  short sVar1;
  undefined2 uVar2;
  short sVar3;
  short sVar4;
  ushort uVar5;
  
  uVar5 = DAT_00fd96;
  if ((uVar5 & 4) == 0) {
    uVar2 = DAT_00f7ba;
    DAT_00f7be = uVar2;
    uVar2 = v_cc30_pwm_per;
    DAT_00f7bc = uVar2;
    uVar5 = P7;
    P7 = uVar5 | 0x40;
    uVar5 = DP7;
    DP7 = uVar5 & 0xffbf;
    uVar5 = DP7;
    DP7 = uVar5 | 0x40;
    CC10IC = 0x4d;
    sVar3 = v_cc30_pwm_per;
    sVar4 = DAT_00f7ba;
    sVar1 = T8;
    CC30 = (sVar3 - sVar4) + sVar1;
    uVar5 = CCM7;
    CCM7 = uVar5 & 0xf0ff | 0xd00;
  }
  else {
    uVar2 = DAT_00f7ba;
    DAT_00f7be = uVar2;
    uVar2 = v_cc30_pwm_per;
    DAT_00f7bc = uVar2;
    uVar5 = P7;
    P7 = uVar5 | 0x40;
    uVar5 = DP7;
    DP7 = uVar5 & 0xffbf;
    uVar5 = DP7;
    DP7 = uVar5 | 0x40;
    CC10IC = 0x4d;
    sVar3 = v_cc30_pwm_per;
    sVar4 = DAT_00f7ba;
    sVar1 = T8;
    CC30 = (sVar3 - sVar4) + sVar1;
    uVar5 = CCM7;
    CCM7 = uVar5 & 0xf0ff | 0xd00;
  }
  uVar5 = P7;
  P7 = uVar5 & 0xfffd;
  uVar5 = DP7;
  DP7 = uVar5 & 0xfffd;
  uVar5 = DP7;
  DP7 = uVar5 | 2;
  PW1 = 0xffff;
  PW1 = 0;
  uVar5 = PWMCON0;
  PWMCON0 = uVar5 | 0x22;
  uVar5 = PWMCON1;
  PWMCON1 = uVar5 | 2;
  uVar5 = PWMCON0;
  PWMCON0 = uVar5 | 0x200;
  uVar2 = DAT_00f7aa;
  DAT_00f7ae = uVar2;
  uVar2 = v_evap_pwm_per;
  DAT_00f7ac = uVar2;
  uVar5 = P8;
  P8 = uVar5 | 0x20;
  uVar5 = DP8;
  DP8 = uVar5 & 0xffdf;
  uVar5 = DP8;
  DP8 = uVar5 | 0x20;
  CRIC = 0x51;
  sVar3 = v_evap_pwm_per;
  sVar4 = DAT_00f7aa;
  sVar1 = T8;
  CC21 = (sVar3 - sVar4) + sVar1;
  uVar5 = CCM5;
  CCM5 = uVar5 & 0xff2f | 0xf0;
  uVar5 = P8;
  P8 = uVar5 | 8;
  uVar5 = DP8;
  DP8 = uVar5 & 0xfff7;
  uVar5 = DP8;
  DP8 = uVar5 | 8;
  T5IC = 0x4e;
  sVar3 = v_cool_fan_duty;
  sVar1 = T8;
  CC19 = (0xea6 - sVar3) + sVar1;
  uVar5 = CCM4;
  CCM4 = uVar5 & 0xfff | 0xd000;
  DAT_00f5ab = 1;
  uVar5 = DP7;
  DP7 = uVar5 & 0xfffb;
  uVar5 = P7;
  P7 = uVar5 & 0xfffb;
  uVar5 = DP7;
  DP7 = uVar5 | 4;
  PW2 = 0;
  DAT_00fe3c = 0x4e1;
  uVar5 = PWMCON0;
  PWMCON0 = uVar5 | 0x40;
  sVar1 = PP2;
  uVar5 = DAT_00fb5c;
  PW2 = (short)((uint)(sVar1 + 1) * (uint)uVar5 >> 0x10);
  uVar2 = DAT_00fe3c;
  DAT_00fb60 = uVar2;
  uVar2 = PW2;
  DAT_00fb5c = uVar2;
  DAT_00f5a8 = 0;
  DAT_00fb62 = 300;
  uVar2 = DAT_00fb5c;
  DAT_00fb64 = uVar2;
  uVar5 = PWMCON0;
  PWMCON0 = uVar5 | 0x404;
  uVar5 = PWMCON1;
  PWMCON1 = uVar5 | 4;
  DAT_00f5b0 = 1;
  uVar5 = DP7;
  DP7 = uVar5 & 0xfff7;
  uVar5 = P7;
  P7 = uVar5 & 0xfff7;
  uVar5 = DP7;
  DP7 = uVar5 | 8;
  PW3 = 0;
  DAT_00fe3e = 0x4e1;
  uVar5 = PWMCON0;
  PWMCON0 = uVar5 | 0x80;
  sVar1 = PP3;
  uVar5 = DAT_00fb72;
  PW3 = (short)((uint)(sVar1 + 1) * (uint)uVar5 >> 0x10);
  uVar2 = DAT_00fe3e;
  DAT_00fb76 = uVar2;
  uVar2 = PW3;
  DAT_00fb72 = uVar2;
  DAT_00f5ad = 0;
  DAT_00fb78 = 300;
  uVar2 = DAT_00fb72;
  DAT_00fb7a = uVar2;
  uVar5 = PWMCON0;
  PWMCON0 = uVar5 | 0x808;
  uVar5 = PWMCON1;
  PWMCON1 = uVar5 | 8;
  uVar5 = PWMCON0;
  if ((uVar5 & 0x100) == 0) {
    io_thr_pwm_init();
    uVar5 = PWMCON0;
    PWMCON0 = uVar5 | 0x100;
  }
  uVar5 = P8;
  P8 = uVar5 | 4;
  uVar5 = DP8;
  DP8 = uVar5 & 0xfffb;
  uVar5 = DP8;
  DP8 = uVar5 | 4;
  T4IC = 0x55;
  sVar3 = v_lam_htr1_duty;
  sVar1 = T8;
  CC18 = (-0x48e5 - sVar3) + sVar1;
  uVar5 = CCM4;
  CCM4 = uVar5 & 0xf0ff | 0xd00;
  uVar5 = P8;
  P8 = uVar5 | 0x80;
  uVar5 = DP8;
  DP8 = uVar5 & 0xff7f;
  uVar5 = DP8;
  DP8 = uVar5 | 0x80;
  S0RIC = 0x54;
  sVar3 = v_lam_htr2_duty;
  sVar1 = T8;
  CC23 = (-0x48e5 - sVar3) + sVar1;
  uVar5 = CCM5;
  CCM5 = uVar5 & 0xfff | 0xd000;
  uVar5 = CC3IC;
  if ((uVar5 & 0x40) == 0) {
    CC3IC = 0xee;
  }
  else {
    uVar5 = CC3IC;
    CC3IC = uVar5 | 0x80;
  }
  return;
}


/* ---- disassembly ----
0e839c  mov [-r0],r9
0e839e  jnb 0xfd96.0x2,0x0e83d6
0e83a2  mov r4,0xf7ba
0e83a6  mov 0xf7be,r4
0e83aa  mov r5,0xf7b8
0e83ae  mov 0xf7bc,r5
0e83b2  bset 0xffd0.0x6
0e83b4  extr #0x1
0e83b6  bclr 0xffd2.0x6
0e83b8  bset 0xffd2.0x6
0e83ba  extr #0x1
0e83bc  mov 0xff8c,#0x4d
0e83c0  mov r2,0xf7b8
0e83c4  sub r2,0xf7ba
0e83c8  add r2,0xf052
0e83cc  mov 0xfe7c,r2
0e83d0  bfldh 0xff28,#0xf,#0xd
0e83d4  jmpr cc_UC,0x0e8408
0e83d6  LAB_0e83d6: mov r4,0xf7ba
0e83da  mov 0xf7be,r4
0e83de  mov r5,0xf7b8
0e83e2  mov 0xf7bc,r5
0e83e6  bset 0xffd0.0x6
0e83e8  extr #0x1
0e83ea  bclr 0xffd2.0x6
0e83ec  bset 0xffd2.0x6
0e83ee  extr #0x1
0e83f0  mov 0xff8c,#0x4d
0e83f4  mov r2,0xf7b8
0e83f8  sub r2,0xf7ba
0e83fc  add r2,0xf052
0e8400  mov 0xfe7c,r2
0e8404  bfldh 0xff28,#0xf,#0xd
0e8408  LAB_0e8408: bclr 0xffd0.0x1
0e840a  extr #0x1
0e840c  bclr 0xffd2.0x1
0e840e  bset 0xffd2.0x1
0e8410  mov 0xfe32,#0xffff
0e8414  extr #0x1
0e8416  mov 0xfe32,#0x0
0e841a  or 0xff30,#0x22
0e841e  or 0xff32,#0x2
0e8422  bset 0xff30.0x9
0e8424  mov r4,0xf7aa
0e8428  mov 0xf7ae,r4
0e842c  mov r5,0xf7a8
0e8430  mov 0xf7ac,r5
0e8434  bset 0xffd4.0x5
0e8436  extr #0x1
0e8438  bclr 0xffd6.0x5
0e843a  bset 0xffd6.0x5
0e843c  extr #0x1
0e843e  mov 0xff6a,#0x51
0e8442  mov r2,0xf7a8
0e8446  sub r2,0xf7aa
0e844a  add r2,0xf052
0e844e  mov 0xfe6a,r2
0e8452  bfldl 0xff24,#0xd0,#0xf0
0e8456  bset 0xffd4.0x3
0e8458  extr #0x1
0e845a  bclr 0xffd6.0x3
0e845c  bset 0xffd6.0x3
0e845e  extr #0x1
0e8460  mov 0xff66,#0x4e
0e8464  mov r2,#0xea6
0e8468  sub r2,0xf7c4
0e846c  add r2,0xf052
0e8470  mov 0xfe66,r2
0e8474  bfldh 0xff22,#0xf0,#0xd0
0e8478  mov r9,#0x12c
0e847c  movb RL4,#0x1
0e847e  movb 0xf5ab,RL4
0e8482  extr #0x1
0e8484  bclr 0xffd2.0x2
0e8486  bclr 0xffd0.0x2
0e8488  bset 0xffd2.0x2
0e848a  extr #0x1
0e848c  mov 0xfe34,#0x0
0e8490  extr #0x1
0e8492  mov 0xfe3c,#0x4e1
0e8496  bset 0xff30.0x6
0e8498  mov r4,0xf03c
0e849c  add r4,#0x1
0e849e  mov r2,0xfb5c
0e84a2  mulu r4,r2
0e84a4  mov r5,0xfe0c
0e84a8  mov r4,0xfe0e
0e84ac  mov r4,r5
0e84ae  mov r5,0xff1c
0e84b2  mov 0xfe34,r4
0e84b6  extr #0x1
0e84b8  mov 0xfb60,0xfe3c
0e84bc  mov 0xfb5c,0xfe34
0e84c0  movb 0xf5a8,0xff1c
0e84c4  mov 0xfb62,r9
0e84c8  mov r5,0xfb5c
0e84cc  mov 0xfb64,r5
0e84d0  or 0xff30,#0x404
0e84d4  or 0xff32,#0x4
0e84d8  mov r9,#0x12c
0e84dc  movb RL4,#0x1
0e84de  movb 0xf5b0,RL4
0e84e2  extr #0x1
0e84e4  bclr 0xffd2.0x3
0e84e6  bclr 0xffd0.0x3
0e84e8  bset 0xffd2.0x3
0e84ea  extr #0x1
0e84ec  mov 0xfe36,#0x0
0e84f0  extr #0x1
0e84f2  mov 0xfe3e,#0x4e1
0e84f6  bset 0xff30.0x7
0e84f8  mov r4,0xf03e
0e84fc  add r4,#0x1
0e84fe  mov r2,0xfb72
0e8502  mulu r4,r2
0e8504  mov r5,0xfe0c
0e8508  mov r4,0xfe0e
0e850c  mov r4,r5
0e850e  mov r5,0xff1c
0e8512  mov 0xfe36,r4
0e8516  extr #0x1
0e8518  mov 0xfb76,0xfe3e
0e851c  mov 0xfb72,0xfe36
0e8520  movb 0xf5ad,0xff1c
0e8524  mov 0xfb78,r9
0e8528  mov r5,0xfb72
0e852c  mov 0xfb7a,r5
0e8530  or 0xff30,#0x808
0e8534  or 0xff32,#0x8
0e8538  jb 0xff30.0x8,0x0e8542
0e853c  calls 0x0e6fc2
0e8540  bset 0xff30.0x8
0e8542  LAB_0e8542: bset 0xffd4.0x2
0e8544  extr #0x1
0e8546  bclr 0xffd6.0x2
0e8548  bset 0xffd6.0x2
0e854a  extr #0x1
0e854c  mov 0xff64,#0x55
0e8550  mov r4,#0xb71b
0e8554  sub r4,0xf7c0
0e8558  add r4,0xf052
0e855c  mov 0xfe64,r4
0e8560  bfldh 0xff22,#0xf,#0xd
0e8564  bset 0xffd4.0x7
0e8566  extr #0x1
0e8568  bclr 0xffd6.0x7
0e856a  bset 0xffd6.0x7
0e856c  extr #0x1
0e856e  mov 0xff6e,#0x54
0e8572  mov r4,#0xb71b
0e8576  sub r4,0xf7c2
0e857a  add r4,0xf052
0e857e  mov 0xfe6e,r4
0e8582  bfldh 0xff24,#0xf0,#0xd0
0e8586  extr #0x1
0e8588  jb 0xff7e.0x6,0x0e8594
0e858c  extr #0x1
0e858e  mov 0xff7e,#0xee
0e8592  jmpr cc_UC,0x0e8598
0e8594  LAB_0e8594: extr #0x1
0e8596  bset 0xff7e.0x7
0e8598  LAB_0e8598: mov r9,[r0+]
0e859a  rets
*/
