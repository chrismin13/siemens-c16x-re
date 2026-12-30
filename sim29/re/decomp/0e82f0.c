// nvm_lock_dispatch @ 0e82f0  (26 bytes)

/* EEPROM/power-down inhibit reference-count dispatcher: R12=0 calls nvm_lock_inc 0e830a, R12=1
   calls nvm_lock_dec 0e831e */

void nvm_lock_dispatch(short param_1)

{
  if (param_1 == 0) {
    nvm_lock_inc();
  }
  else if (param_1 == 1) {
    nvm_lock_dec(1);
  }
  return;
}


/* ---- disassembly ----
0e82f0  mov [-r0],r12
0e82f2  cmp r12,#0x0
0e82f4  jmpr cc_EQ,0x0e82fc
0e82f6  cmp r12,#0x1
0e82f8  jmpr cc_EQ,0x0e8302
0e82fa  jmpr cc_UC,0x0e8306
0e82fc  LAB_0e82fc: calls 0x0e830a
0e8300  jmpr cc_UC,0x0e8306
0e8302  LAB_0e8302: calls 0x0e831e
0e8306  LAB_0e8306: add r0,#0x2
0e8308  rets
*/
