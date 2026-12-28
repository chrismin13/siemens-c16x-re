// sys_call_ca774_ca8f0 @ 0d5422  (14 bytes)

/* 1 s (task 0x44): heater checks of the front (0ca774) and rear (0ca8f0) oxygen sensor */

void sys_call_ca774_ca8f0(void)

{
  lam_htr_front_mon(1);
  lam_htr_rear_mon(1);
  return;
}


/* ---- disassembly ----
0d5422  mov r12,#0x1
0d5424  calls 0x0ca774
0d5428  mov r12,#0x1
0d542a  calls 0x0ca8f0
0d542e  rets
*/
