// evap_off_timer_100ms @ 0a9b40  (18 bytes)

/* 100 ms (task 0x32 0d2a3e): saturating increment of EVAP purge-off elapsed timer 0xCA28 (compared
   against 0xF1E36=65 s in Focus, 0 in Morgan) */

void evap_off_timer_100ms(void)

{
  short sVar1;
  
  sVar1 = v_evap_off_tmr;
  if (sVar1 != -1) {
    v_evap_off_tmr = sVar1 + 1;
  }
  return;
}


/* ---- disassembly ----
0a9b40  mov r4,0xca28
0a9b44  cmp r4,#0xffff
0a9b48  jmpr cc_NC,0x0a9b50
0a9b4a  add r4,#0x1
0a9b4c  mov 0xca28,r4
0a9b50  LAB_0a9b50: rets
*/
