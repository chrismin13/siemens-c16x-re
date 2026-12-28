// sys_wdm_qa_task @ 0c7344  (30 bytes)

/* task 0x59 (queued by sys_wdm_exchange 099b88): EGAS Level-3 watchdog Q/A functional self-test;
   runs 0c738a..0c799c on test vector 0xCF0E -> answer 0xE7C4 */

void sys_wdm_qa_task(void)

{
  sys_wdm_qa_load_vec();
  sys_wdm_qa_perm_tq();
  sys_wdm_qa_act_tq();
  sys_wdm_qa_tq_cmp();
  sys_wdm_qa_cut_chk();
  sys_wdm_qa_react();
  sys_wdm_qa_pack_ans();
  return;
}


/* ---- disassembly ----
0c7344  calls 0x0c738a
0c7348  calls 0x0c7516
0c734c  calls 0x0c76ba
0c7350  calls 0x0c7858
0c7354  calls 0x0c78d2
0c7358  calls 0x0c7910
0c735c  calls 0x0c799c
0c7360  rets
*/
