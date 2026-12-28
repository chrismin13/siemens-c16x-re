// diag_ae_cpid23 @ 0b951c  (84 bytes)

/* Tester $AE 23: runs the radiator fan at stage 0 to CBC1 (2 on this car), a higher number is
   refused (NRC 12). Works in any engine state and replaces the normal cooling request (0b64f8), so
   stage 0 holds the fan OFF even with a hot engine until the test ends (give back, AE 00, 5 s
   without the tester). Stores nothing */

void diag_ae_cpid23(void)

{
  if (v_fan_stage_max < DAT_00c738) {
    v_diag_nrc = 0x12;
  }
  else {
    if (DAT_00c736 == '\a') {
      DAT_00d352 = DAT_00d352 | DAT_00d0f6;
      DAT_00d354 = DAT_00d354 | DAT_00d0f8;
      DAT_00c8fd = DAT_00c738;
      return;
    }
    if (DAT_00c736 == '\0') {
      DAT_00d352 = DAT_00d352 & ~DAT_00d0f6;
      DAT_00d354 = DAT_00d354 & ~DAT_00d0f8;
      return;
    }
    v_diag_nrc = 0x31;
  }
  diag_devctl_stop_all();
  return;
}


/* ---- disassembly ----
0b951c  mov r12,0xd0f6
0b9520  mov r13,0xd0f8
0b9524  movb RL1,0xc738
0b9528  cmpb RL1,0xcbc1
0b952c  jmpr cc_UGT,0x0b9562
0b952e  movb RL2,0xc736
0b9532  cmpb RL2,#0x7
0b9534  jmpr cc_NE,0x0b9544
0b9536  or 0xd352,r12
0b953a  or 0xd354,r13
0b953e  movb 0xc8fd,RL1
0b9542  rets
0b9544  LAB_0b9544: movb RL1,0xc736
0b9548  jmpr cc_NE,0x0b9558
0b954a  cpl r12
0b954c  cpl r13
0b954e  and 0xd352,r12
0b9552  and 0xd354,r13
0b9556  rets
0b9558  LAB_0b9558: movb RL1,#0x31
0b955c  movb 0xf435,RL1
0b9560  jmpr cc_UC,0x0b956a
0b9562  LAB_0b9562: movb RL1,#0x12
0b9566  movb 0xf435,RL1
0b956a  LAB_0b956a: calls 0x0b908a
0b956e  rets
*/
