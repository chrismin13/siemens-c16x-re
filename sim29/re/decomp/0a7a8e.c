// cool_fan_boot_init @ 0a7a8e  (246 bytes)

/* Boot init (0dd90c): initializes P7.6 CC30 soft-PWM frequency 0xC980=110 Hz (0x6E), sets 0xFD96.2
   (relay default), 0xC978=0x4000, 0xE0D2=0x40, starts 60 s timer 0xF838 and queues Q2 task 0x45
   (0a840e) */

void cool_fan_boot_init(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  
  uVar1 = DAT_00fd96;
  DAT_00fd96 = uVar1 | 4;
  v_fan_pwm_freq = 0x6e;
  DAT_00f7b0 = 0x6e;
  DAT_00f7b2 = 0;
  uVar1 = DAT_00f7b4;
  sVar4 = DAT_00f7b6;
  if (-sVar4 == (ushort)(0x6e < uVar1) && uVar1 == 0x6e) {
    DAT_00f7ba = 0;
  }
  else {
    uVar1 = DAT_00f7b0;
    uVar3 = DAT_00f7b2;
    if ((uVar3 - 5 != (ushort)(uVar1 < 0xb8d8) || uVar1 != 0xb8d8) &&
        (4 < uVar3 && (uVar3 != 5 || uVar1 >= 0xb8d8))) {
      DAT_00f7b0 = 0xb8d8;
      DAT_00f7b2 = 5;
    }
    uVar1 = DAT_00f7b0;
    sVar4 = DAT_00f7b2;
    if (sVar4 == 0 && uVar1 < 6) {
      DAT_00f7b0 = 6;
      DAT_00f7b2 = 0;
    }
    uVar1 = DAT_00fd94;
    DAT_00fd94 = uVar1 | 0x8000;
    uVar1 = DAT_00f7b0;
    v_cc30_pwm_per = (short)(0x5b8d8 / (uint)uVar1) + -1;
    DAT_00f7ba = 0;
    uVar1 = DAT_00fd94;
    DAT_00fd94 = uVar1 & 0x7fff;
    uVar2 = DAT_00f7b0;
    uVar5 = DAT_00f7b2;
    DAT_00f7b4 = uVar2;
    DAT_00f7b6 = uVar5;
  }
  v_fan_ect_filt = 0x4000;
  DAT_00e0d2 = 0x40;
  uVar1 = v_fan_flags_fd26;
  v_fan_flags_fd26 = uVar1 | 8;
  DAT_00f838 = 0x3c;
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x45;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  return;
}


/* ---- disassembly ----
0a7a8e  bset 0xfd96.0x2
0a7a90  mov r4,#0x6e
0a7a94  mov 0xc980,r4
0a7a98  mov r5,#0x0
0a7a9a  mov 0xf7b0,r4
0a7a9e  mov 0xf7b2,r5
0a7aa2  sub r4,0xf7b4
0a7aa6  subc r5,0xf7b6
0a7aaa  jmpr cc_EQ,0x0a7b24
0a7aac  mov r4,0xf7b0
0a7ab0  mov r5,0xf7b2
0a7ab4  sub r4,#0xb8d8
0a7ab8  subc r5,#0x5
0a7aba  jmpr cc_ULE,0x0a7aca
0a7abc  mov r4,#0xb8d8
0a7ac0  mov r5,#0x5
0a7ac2  mov 0xf7b0,r4
0a7ac6  mov 0xf7b2,r5
0a7aca  LAB_0a7aca: mov r4,0xf7b0
0a7ace  mov r5,0xf7b2
0a7ad2  sub r4,#0x6
0a7ad4  subc r5,#0x0
0a7ad6  jmpr cc_NC,0x0a7ae2
0a7ad8  mov r4,#0x6
0a7ada  mov 0xf7b0,r4
0a7ade  mov 0xf7b2,0xff1c
0a7ae2  LAB_0a7ae2: bset 0xfd94.0xf
0a7ae4  mov r4,0xf7b0
0a7ae8  mov 0xfe0c,#0x5
0a7aec  mov 0xfe0e,#0xb8d8
0a7af0  divlu r4
0a7af2  mov r4,0xfe0e
0a7af6  mov r5,0xfe0e
0a7afa  sub r5,#0x1
0a7afc  mov 0xf7b8,r5
0a7b00  mov r2,#0x0
0a7b02  mulu r5,r2
0a7b04  mov r5,0xfe0c
0a7b08  mov r4,0xfe0e
0a7b0c  mov 0xf7ba,0xfe0c
0a7b10  bclr 0xfd94.0xf
0a7b12  mov r4,0xf7b0
0a7b16  mov r5,0xf7b2
0a7b1a  mov 0xf7b4,r4
0a7b1e  mov 0xf7b6,r5
0a7b22  jmpr cc_UC,0x0a7b38
0a7b24  LAB_0a7b24: mov r4,0xf7b8
0a7b28  mov r2,#0x0
0a7b2a  mulu r4,r2
0a7b2c  mov r5,0xfe0c
0a7b30  mov r4,0xfe0e
0a7b34  mov 0xf7ba,0xfe0c
0a7b38  LAB_0a7b38: mov r4,#0x4000
0a7b3c  mov 0xc978,r4
0a7b40  movb RL4,#0x40
0a7b44  movb 0xe0d2,RL4
0a7b48  bset 0xfd26.0x3
0a7b4a  mov r4,#0x3c
0a7b4e  mov 0xf838,r4
0a7b52  movb RL4,#0x45
0a7b56  movbz r5,0xf433
0a7b5a  movb [r5+#0xf456],RL4
0a7b5e  movb RL4,0xf433
0a7b62  addb RL4,#0x1
0a7b64  andb RL4,#0x7f
0a7b68  movb 0xf433,RL4
0a7b6c  cmpb RL4,0xf432
0a7b70  jmpr cc_NE,0x0a7b82
0a7b72  bset 0xfd96.0x7
0a7b74  movb RL5,0xf432
0a7b78  addb RL5,#0x1
0a7b7a  andb RL5,#0x7f
0a7b7e  movb 0xf432,RL5
0a7b82  LAB_0a7b82: rets
*/
