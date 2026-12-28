// cru_counters_reset @ 0b35a0  (26 bytes)

/* clears 0xD186, 0xD188, 0xC7C5, 0xC7C3, 0xC7C2, FD3C.7 (latched fault), FD3C.11 (brake seen once)
    */

void cru_counters_reset(void)

{
  v_cru_overspeed_cnt = 0;
  v_cru_underspeed_cnt = 0;
  v_cru_at_ratio_hold = 0;
  v_cru_accel_oor_cnt = 0;
  v_cru_flags = v_cru_flags & 0xf77f;
  v_cru_cancel_reason = 0;
  return;
}


/* ---- disassembly ----
0b35a0  mov 0xd186,0xff1c
0b35a4  mov 0xd188,0xff1c
0b35a8  movb 0xc7c5,0xff1c
0b35ac  bclr 0xfd3c.0x7
0b35ae  movb 0xc7c3,0xff1c
0b35b2  bclr 0xfd3c.0xb
0b35b4  movb 0xc7c2,0xff1c
0b35b8  rets
*/
