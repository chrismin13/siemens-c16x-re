// ccp_daq_evt_seg @ 0a98e0  (28 bytes)

/* Task 0x67, once per ignition segment (queued in 0d5b4e): sends the CCP measuring list of the
   cylinder now in turn, list 0 to 3 = 0xCAE0; what did not fit is marked in 0xCF5E for another try
   (0a98e0). Old name ccp_daq_evt_var. Dormant here */

void ccp_daq_evt_seg(void)

{
  char cVar1;
  
  cVar1 = ccp_daq_send_list(v_seg_cyl_cur);
  if (cVar1 == '\0') {
    v_ccp_daq_retry = v_ccp_daq_retry | 0x8000U >> (ushort)v_seg_cyl_cur;
  }
  return;
}


/* ---- disassembly ----
0a98e0  movbz r12,0xcae0
0a98e4  calls 0x0a9850
0a98e8  cmpb RL4,#0x0
0a98ea  jmpr cc_NE,0x0a98fa
0a98ec  movbz r12,0xcae0
0a98f0  mov r13,#0x8000
0a98f4  shr r13,r12
0a98f6  or 0xcf5e,r13
0a98fa  LAB_0a98fa: rets
*/
