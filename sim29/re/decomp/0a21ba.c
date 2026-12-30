// kwp_sec_lockout_tmr2_cb @ 0a21ba  (4 bytes)

/* 1 s soft-timer 2 callback (0xF830): clears KWP $27 SecurityAccess 10-second lockout flag
   0xFD06.15 */

void kwp_sec_lockout_tmr2_cb(void)

{
  ushort uVar1;
  
  uVar1 = v_kwp_flags;
  v_kwp_flags = uVar1 & 0x7fff;
  return;
}


/* ---- disassembly ----
0a21ba  bclr 0xfd06.0xf
0a21bc  rets
*/
