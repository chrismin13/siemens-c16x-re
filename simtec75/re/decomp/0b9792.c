// diag_ae_cpid3a @ 0b9792  (36 bytes)

/* Tester $AE 3A: opens the throttle nearly fully (cal 707f8 = 11105 counts, FD48.15) with the
   engine stopped, and lets go again. If the engine has not come to rest yet (F3BE not 5) it first
   asks for throttle test mode (CE0C.7, 0cff50). Ended by 'off' or stop all. Stores nothing */

void diag_ae_cpid3a(void)

{
  if (DAT_00c736 == '\a') {
    DAT_00fd48 = DAT_00fd48 | 0x8000;
    return;
  }
  if (DAT_00c736 != '\0') {
    v_diag_nrc = 0x31;
    diag_devctl_stop_all();
    return;
  }
  DAT_00fd48 = DAT_00fd48 & 0x7fff;
  return;
}


/* ---- disassembly ----
0b9792  movb RL1,0xc736
0b9796  cmpb RL1,#0x7
0b9798  jmpr cc_NE,0x0b979e
0b979a  bset 0xfd48.0xf
0b979c  rets
0b979e  LAB_0b979e: movb RL1,0xc736
0b97a2  jmpr cc_NE,0x0b97a8
0b97a4  bclr 0xfd48.0xf
0b97a6  rets
0b97a8  LAB_0b97a8: movb RL1,#0x31
0b97ac  movb 0xf435,RL1
0b97b0  calls 0x0b908a
0b97b4  rets
*/
