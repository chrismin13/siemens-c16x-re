// ccp_daq_evt_4 @ 0a98fc  (20 bytes)

/* Task 0x68, every 10 ms (queued at 096ee2 in the scheduler, lowest priority): sends CCP measuring
   list 4; if not all fitted, 0xCF5E = 0x0800 marks it for another try (0a98fc). Dormant here */

void ccp_daq_evt_4(void)

{
  char cVar1;
  
  cVar1 = ccp_daq_send_list(4);
  if (cVar1 == '\0') {
    v_ccp_daq_retry = v_ccp_daq_retry | 0x800;
  }
  return;
}


/* ---- disassembly ----
0a98fc  mov r12,#0x4
0a98fe  calls 0x0a9850
0a9902  cmpb RL4,#0x0
0a9904  jmpr cc_NE,0x0a990e
0a9906  mov r12,#0x800
0a990a  or 0xcf5e,r12
0a990e  LAB_0a990e: rets
*/
