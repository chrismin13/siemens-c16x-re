// ccp_task_25_10ms_daq @ 0a4ae8  (20 bytes)

/* Task 0x25 (10 ms Q1 CCP DAQ, dev mode): sends DAQ list 4 via 0a4a26; if incomplete sets pending
   bit 0x0800 in DPP2 0xB84E */

void ccp_task_25_10ms_daq(void)

{
  char cVar1;
  
  cVar1 = ccp_daq_list_send(4);
  if (cVar1 == '\0') {
    DAT_0ff84e = DAT_0ff84e | 0x800;
  }
  return;
}


/* ---- disassembly ----
0a4ae8  mov r12,#0x4
0a4aea  calls 0x0a4a26
0a4aee  cmpb RL4,#0x0
0a4af0  jmpr cc_NE,0x0a4afa
0a4af2  mov r4,#0x800
0a4af6  or 0xb84e,r4
0a4afa  LAB_0a4afa: rets
*/
