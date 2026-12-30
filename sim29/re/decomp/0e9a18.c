// sys_hw_shutdown @ 0e9a18  (208 bytes)

/* Boot-table entry 0x90210: safe HW shutdown (disables cal-RAM window,
   inj/ign/crk/PWM/PW1..3/knock/ADC/tick, resets ports, drops main relay 0xFDC4.8 via 0e6bf4, waits
   2 ms, clears PSW.IEN, calls 09a3cc, inverts 0xE776) (S75 097aea) */

void sys_hw_shutdown(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  short sVar4;
  
  uVar2 = DAT_00fd96;
  if (((byte)((ushort)uVar2 >> 8) & 2) == 2) {
    __atomic(2);
    ADDRSEL2 = 0x8000;
  }
  uVar1 = DAT_00fd96;
  DAT_00fd96 = uVar1 & 0xf7ff;
  inj_hw_off();
  ign_hw_off();
  crk_capture_stop();
  io_pwm_stop();
  uVar1 = PWMCON0;
  PWMCON0 = uVar1 & 0xddfd;
  uVar1 = PWMCON1;
  PWMCON1 = uVar1 & 0xffdd;
  uVar1 = P7;
  P7 = uVar1 & 0xfffd;
  __atomic(1);
  uVar1 = CCM7;
  CCM7 = uVar1 & 0xf0ff;
  uVar1 = CC10IC;
  CC10IC = uVar1 & 0xffbf;
  uVar1 = P7;
  P7 = uVar1 | 0x40;
  __atomic(1);
  uVar1 = CCM4;
  CCM4 = uVar1 & 0xfff;
  uVar1 = T5IC;
  T5IC = uVar1 & 0xffbf;
  uVar1 = P8;
  P8 = uVar1 | 8;
  uVar1 = CCM2;
  CCM2 = uVar1 & 0xf0ff;
  uVar1 = CC10IC;
  CC10IC = uVar1 | 0xff;
  DAT_00f5ab = 1;
  uVar1 = PWMCON0;
  PWMCON0 = uVar1 & 0xbbbb;
  uVar1 = PWMCON1;
  PWMCON1 = uVar1 & 0xffbb;
  uVar1 = P7;
  P7 = uVar1 | 4;
  uVar1 = CCM2;
  CCM2 = uVar1 & 0xfff;
  uVar1 = CC11IC;
  CC11IC = uVar1 | 0xff;
  DAT_00f5b0 = 1;
  uVar1 = PWMCON0;
  PWMCON0 = uVar1 & 0x7777;
  uVar1 = PWMCON1;
  PWMCON1 = uVar1 & 0xff77;
  uVar1 = P7;
  P7 = uVar1 | 8;
  knk_window_hw_stop();
  io_adc_stop();
  io_port_init();
  sVar3 = T1;
  do {
    sVar4 = T1;
  } while ((ushort)(sVar4 - sVar3) < 0x2ee);
  uVar1 = DAT_00fd9c;
  DAT_00fd9c = uVar1 & 0xfff7;
  uVar1 = DAT_00fd9c;
  if ((uVar1 & 4) == 0) {
    uVar1 = v_odrvA_out;
    v_odrvA_out = uVar1 & 0xfeff;
  }
  uVar2 = v_odrvA_out;
  io_odrvA_cfg_send(uVar2);
  sVar3 = T1;
  do {
    uVar1 = v_ssc_job_flags;
    if ((uVar1 & 0x2000) == 0) break;
    sVar4 = T1;
  } while ((ushort)(sVar4 - sVar3) < 0x2ee);
  uVar1 = PSW;
  PSW = uVar1 & 0xf7ff;
  sys_rst_fallback_clear();
  uVar1 = v_ram_blk_csum;
  v_ram_blk_csum = ~uVar1;
  return;
}


/* ---- disassembly ----
0e9a18  mov [-r0],r9
0e9a1a  movb RL4,#0x0
0e9a1c  bmov r4.0x0,0xfd96.0x9
0e9a20  cmpb RL4,#0x1
0e9a22  jmpa cc_NE,0x0e9a2e
0e9a26  atomic #0x2
0e9a28  mov 0xfe1a,#0x8000
0e9a2c  nop
0e9a2e  LAB_0e9a2e: bclr 0xfd96.0xb
0e9a30  calls 0x0e6634
0e9a34  calls 0x0e621e
0e9a38  calls 0x0e5ebc
0e9a3c  calls 0x0e859c
0e9a40  and 0xff30,#0xddfd
0e9a44  and 0xff32,#0xffdd
0e9a48  bclr 0xffd0.0x1
0e9a4a  atomic #0x1
0e9a4c  bfldh 0xff28,#0xf,#0x0
0e9a50  extr #0x1
0e9a52  bclr 0xff8c.0x6
0e9a54  bset 0xffd0.0x6
0e9a56  atomic #0x1
0e9a58  bfldh 0xff22,#0xf0,#0x0
0e9a5c  extr #0x1
0e9a5e  bclr 0xff66.0x6
0e9a60  bset 0xffd4.0x3
0e9a62  bfldh 0xff56,#0xf,#0x0
0e9a66  bfldl 0xff8c,#0x0,#0xff
0e9a6a  movb RL4,#0x1
0e9a6c  movb 0xf5ab,RL4
0e9a70  and 0xff30,#0xbbbb
0e9a74  and 0xff32,#0xffbb
0e9a78  bset 0xffd0.0x2
0e9a7a  bfldh 0xff56,#0xf0,#0x0
0e9a7e  bfldl 0xff8e,#0x0,#0xff
0e9a82  movb 0xf5b0,RL4
0e9a86  and 0xff30,#0x7777
0e9a8a  and 0xff32,#0xff77
0e9a8e  bset 0xffd0.0x3
0e9a90  calls 0x0e68ac
0e9a94  calls 0x0e3064
0e9a98  calls 0x0e69c4
0e9a9c  mov r9,0xfe52
0e9aa0  LAB_0e9aa0: mov r4,0xfe52
0e9aa4  sub r4,r9
0e9aa6  cmp r4,#0x2ee
0e9aaa  jmpr cc_C,0x0e9aa0
0e9aac  bclr 0xfd9c.0x3
0e9aae  jb 0xfd9c.0x2,0x0e9ab4
0e9ab2  bclr 0xfdc4.0x8
0e9ab4  LAB_0e9ab4: mov r12,0xfdc4
0e9ab8  calls 0x0e6bf4
0e9abc  mov r9,0xfe52
0e9ac0  LAB_0e9ac0: jnb 0xfdbc.0xd,0x0e9ad0
0e9ac4  mov r4,0xfe52
0e9ac8  sub r4,r9
0e9aca  cmp r4,#0x2ee
0e9ace  jmpr cc_C,0x0e9ac0
0e9ad0  LAB_0e9ad0: bclr 0xff10.0xb
0e9ad2  nop
0e9ad4  nop
0e9ad6  calls 0x09a3cc
0e9ada  mov r4,0xe776
0e9ade  cpl r4
0e9ae0  mov 0xe776,r4
0e9ae4  mov r9,[r0+]
0e9ae6  rets
*/
