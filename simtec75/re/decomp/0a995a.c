// ccp_daq_retry @ 0a995a  (40 bytes)

/* Task 0x6A, queued when a measurement frame was confirmed (0a981e): sends the rest of the
   lowest-numbered CCP list marked in 0xCF5E and takes the mark away when all is out (0a995a).
   Dormant here */

void ccp_daq_retry(void)

{
  char cVar1;
  short sVar2;
  
  if (v_ccp_daq_retry != 0) {
    sVar2 = 0;
    if (v_ccp_daq_retry != 0) {
      sVar2 = LZCOUNT(v_ccp_daq_retry);
    }
    cVar1 = ccp_daq_send_list(sVar2);
    if (cVar1 != '\0') {
      sVar2 = 0;
      if (v_ccp_daq_retry != 0) {
        sVar2 = LZCOUNT(v_ccp_daq_retry);
      }
      v_ccp_daq_retry = v_ccp_daq_retry & ~(0x8000U >> sVar2);
    }
  }
  return;
}


/* ---- disassembly ----
0a995a  mov r12,0xcf5e
0a995e  jmpr cc_EQ,0x0a9980
0a9960  mov r13,0xcf5e
0a9964  prior r12,r13
0a9966  calls 0x0a9850
0a996a  cmpb RL4,#0x0
0a996c  jmpr cc_EQ,0x0a9980
0a996e  mov r13,0xcf5e
0a9972  prior r12,r13
0a9974  mov r14,#0x8000
0a9978  shr r14,r12
0a997a  cpl r14
0a997c  and 0xcf5e,r14
0a9980  LAB_0a9980: rets
*/
