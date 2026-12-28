// sys_reprog_enter @ 0dfa10  (32 bytes)

/* boot entry table [1] and $A5 03: if crank state 0xF3BE is 0 or 5 (engine stopped): 0xF3BC = 0,
   ADDRSEL2 = 0x402, sys_hw_shutdown (all outputs off); else 0xF3BC = 1 (refused, engine running) */

void sys_reprog_enter(void)

{
  if ((v_crk_sync_state != '\0') && (v_crk_sync_state != '\x05')) {
    v_reprog_refused = 1;
    return;
  }
  v_reprog_refused = 0;
  ADDRSEL2 = 0x402;
  sys_hw_shutdown();
  return;
}


/* ---- disassembly ----
0dfa10  movb RL1,0xf3be
0dfa14  jmpr cc_EQ,0x0dfa1a
0dfa16  cmpb RL1,#0x5
0dfa18  jmpr cc_NE,0x0dfa28
0dfa1a  LAB_0dfa1a: movb 0xf3bc,0xff1c
0dfa1e  mov 0xfe1a,#0x402
0dfa22  calls 0x097aea
0dfa26  rets
0dfa28  LAB_0dfa28: movb RL1,#0x1
0dfa2a  movb 0xf3bc,RL1
0dfa2e  rets
*/
