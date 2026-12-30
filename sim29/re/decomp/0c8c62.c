// air_thr_rate_stall_clr @ 0c8c62  (4 bytes)

/* Stall hook (0ddcb2): clears throttle-rate init flag 0xFD4E.13 */

void air_thr_rate_stall_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_air_flags;
  v_air_flags = uVar1 & 0xdfff;
  return;
}


/* ---- disassembly ----
0c8c62  bclr 0xfd4e.0xd
0c8c64  rets
*/
