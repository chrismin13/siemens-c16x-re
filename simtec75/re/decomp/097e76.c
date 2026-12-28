// io_pwm_stop @ 097e76  (166 bytes)

/* Reverse of io_pwm_init 097c86: PWM, CC16, CC29 and heater interrupts off, P7.0, .2, .3, .5 and
   P8.0 high (P8.1 too with FD76.9), both lambda heaters off (latch bits 8 and 10 high), FDF6.15
   cleared. Called at shutdown and before the adaptation memory is written (0b2190, 0b7faa) */

void io_pwm_stop(void)

{
  ushort uVar1;
  ushort uVar2;
  
  PWMIC = 0;
  T2IC = 0;
  __atomic(1);
  __atomic(1);
  __atomic(1);
  uVar1 = CCM4 & 0xfff;
  CCM4 = uVar1 | 0xf;
  T5IC = 0;
  DAT_00cddc = 1;
  __atomic(1);
  __atomic(1);
  CC9IC = 0;
  DAT_00cde1 = 1;
  CC6IC = 0;
  __atomic(1);
  CCM7 = CCM7 | 0xf0;
  v_sched_evt_enable = v_sched_evt_enable & 0x7fff;
  PWMCON0 = PWMCON0 & 0x2222;
  PWMCON1 = PWMCON1 & 0xff22;
  P7 = P7 | 0x2d;
  __atomic(1);
  __atomic(1);
  CCM2 = CCM2 | 0xff;
  CC8IC = CC8IC & 0xffbf;
  __atomic(3);
  DAT_00fdc8 = DAT_00fdc8 & 0xfaff;
  v_ext_latch = v_ext_latch | 0x500;
  __atomic(3);
  DAT_00a000 = v_ext_latch;
  uVar2 = P8 | 1;
  if ((DAT_00fd76 & 0x200) != 0) {
    T3IC = 0;
    __atomic(1);
    CCM4 = uVar1 | 0xff;
    uVar2 = P8 | 3;
  }
  P8 = uVar2;
  return;
}


/* ---- disassembly ----
097e76  extr #0x2
097e78  mov 0xf17e,#0x0
097e7c  mov 0xff60,#0x0
097e80  atomic #0x1
097e82  bfldl 0xff22,#0x0,#0xf
097e86  bset 0xffd4.0x0
097e88  atomic #0x1
097e8a  atomic #0x1
097e8c  bfldh 0xff22,#0xf0,#0x0
097e90  extr #0x1
097e92  mov 0xff66,#0x0
097e96  movb RL1,#0x1
097e98  movb 0xcddc,RL1
097e9c  and 0xff30,#0xbbbb
097ea0  and 0xff32,#0xffbb
097ea4  bset 0xffd0.0x2
097ea6  atomic #0x1
097ea8  atomic #0x1
097eaa  bfldl 0xff56,#0x0,#0xf0
097eae  mov 0xff8a,#0x0
097eb2  movb 0xcde1,RL1
097eb6  and 0xff30,#0xeeee
097eba  and 0xff32,#0xffee
097ebe  bset 0xffd0.0x0
097ec0  extr #0x1
097ec2  mov 0xff84,#0x0
097ec6  atomic #0x1
097ec8  bfldl 0xff28,#0x0,#0xf0
097ecc  bset 0xffd0.0x5
097ece  bclr 0xfdf6.0xf
097ed0  and 0xff30,#0x7777
097ed4  and 0xff32,#0xff77
097ed8  bset 0xffd0.0x3
097eda  atomic #0x1
097edc  atomic #0x1
097ede  bfldl 0xff56,#0x0,#0xf
097ee2  bclr 0xff88.0x6
097ee4  bclr 0xfdc8.0x8
097ee6  bset 0xfd06.0x8
097ee8  atomic #0x3
097eea  mov r12,0xfd06
097eee  extp 0x2, #0x1
097ef2  mov 0x2000,r12
097ef6  bclr 0xfdc8.0xa
097ef8  bset 0xfd06.0xa
097efa  atomic #0x3
097efc  mov r12,0xfd06
097f00  extp 0x2, #0x1
097f04  mov 0x2000,r12
097f08  jnb 0xfd76.0x9,0x097f1a
097f0c  extr #0x1
097f0e  mov 0xff62,#0x0
097f12  atomic #0x1
097f14  bfldl 0xff22,#0x0,#0xf0
097f18  bset 0xffd4.0x1
097f1a  LAB_097f1a: rets
*/
