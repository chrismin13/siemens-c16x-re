// tq_antijerk_100ms_tmr_cb @ 0d7834  (4 bytes)

/* 100 ms soft-timer 3 (0xF80C) callback: sets anti-jerk timer elapsed flag 0xFD7E.13 */

void tq_antijerk_100ms_tmr_cb(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd7e;
  DAT_00fd7e = uVar1 | 0x2000;
  return;
}


/* ---- disassembly ----
0d7834  bset 0xfd7e.0xd
0d7836  rets
*/
