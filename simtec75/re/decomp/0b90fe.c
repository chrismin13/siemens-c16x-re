// diag_ae_output_bits @ 0b90fe  (98 bytes)

/* Tester $AE on/off outputs; it only notes the request (D34A/D34C = tester has control, D34E/D350 =
   on), the normal owner of each output obeys. CPID 10/01 engine warning lamp, 10/02 service lamp,
   10/04 cruise lamp, 13/10 A/C compressor relay, 15/02 fuel pump, 16/10 tank purge valve fully open
   or shut, 17/00 intake flap valve. Engine must be stopped (some also in factory test mode);
   otherwise NRC E3 and all tests end. Also ends on 'give back', AE 00, 5 s without the tester, or
   ignition on. Stores nothing */

void diag_ae_output_bits(void)

{
  if (DAT_00c736 == '\a') {
    DAT_00d34a = DAT_00d34a | DAT_00d0f6;
    DAT_00d34c = DAT_00d34c | DAT_00d0f8;
    if (DAT_00c73a == -1) {
      DAT_00d34e = DAT_00d34e | DAT_00d0f6;
      DAT_00d350 = DAT_00d350 | DAT_00d0f8;
      return;
    }
    if (DAT_00c73a == '\0') {
      DAT_00d34e = DAT_00d34e & ~DAT_00d0f6;
      DAT_00d350 = DAT_00d350 & ~DAT_00d0f8;
      return;
    }
  }
  else if (DAT_00c736 == '\0') {
    DAT_00d34a = DAT_00d34a & ~DAT_00d0f6;
    DAT_00d34c = DAT_00d34c & ~DAT_00d0f8;
    return;
  }
  v_diag_nrc = 0x31;
  diag_devctl_stop_all();
  return;
}


/* ---- disassembly ----
0b90fe  mov r12,0xd0f6
0b9102  mov r13,0xd0f8
0b9106  movb RL1,0xc736
0b910a  cmpb RL1,#0x7
0b910c  jmpr cc_NE,0x0b913e
0b910e  or 0xd34a,r12
0b9112  or 0xd34c,r13
0b9116  movb RL2,0xc73a
0b911a  cmpb RL2,#0xff
0b911e  jmpr cc_NE,0x0b912a
0b9120  or 0xd34e,r12
0b9124  or 0xd350,r13
0b9128  rets
0b912a  LAB_0b912a: movb RL1,0xc73a
0b912e  jmpr cc_NE,0x0b9152
0b9130  cpl r12
0b9132  cpl r13
0b9134  and 0xd34e,r12
0b9138  and 0xd350,r13
0b913c  rets
0b913e  LAB_0b913e: movb RL1,0xc736
0b9142  jmpr cc_NE,0x0b9152
0b9144  cpl r12
0b9146  cpl r13
0b9148  and 0xd34a,r12
0b914c  and 0xd34c,r13
0b9150  rets
0b9152  LAB_0b9152: movb RL1,#0x31
0b9156  movb 0xf435,RL1
0b915a  calls 0x0b908a
0b915e  rets
*/
