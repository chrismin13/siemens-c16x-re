// drv_vss_capture_init @ 09b06a  (32 bytes)

/* Switches on the input for a separate speed sensor on pin P7.4: capture on every falling edge with
   timer T8 (0xCCM7 low nibble 0xA), interrupt CC28IC = 0x53. The argument (4) goes to 0xCD4D =
   pulses per stored period, and 0xCD4C = 1. Called once from sys_main (097a3e), always, but nothing
   uses the result on this car: 0xFD36.7 is set from the calibration (0aff54), so speed comes over
   CAN (0d4112) */

void drv_vss_capture_init(undefined1 param_1)

{
  DP7 = DP7 & 0xffef;
  DAT_00cd4d = param_1;
  DAT_00cd4c = 1;
  CC0IC = CC0IC & 0xffac | 0xff;
  __atomic(1);
  CCM7 = CCM7 & 0xfff5 | 0xf;
  return;
}


/* ---- disassembly ----
09b06a  extr #0x1
09b06c  bclr 0xffd2.0x4
09b06e  bclr 0xffd2.0x4
09b070  mov r1,r12
09b072  movb 0xcd4d,RL1
09b076  movb RL2,#0x1
09b078  movb 0xcd4c,RL2
09b07c  extr #0x1
09b07e  bfldl 0xff78,#0x53,#0xff
09b082  atomic #0x1
09b084  bfldl 0xff28,#0xa,#0xf
09b088  rets
*/
