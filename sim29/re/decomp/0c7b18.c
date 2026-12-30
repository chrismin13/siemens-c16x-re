// lam_o2_up_start_dly_cb @ 0c7b18  (10 bytes)

/* 100 ms soft-timer 7 callback (0xF814): sets start-delay done 0xFD4C.10 and arms timer 6
   (0xF812=1) */

void lam_o2_up_start_dly_cb(void)

{
  ushort uVar1;
  
  DAT_00f812 = 1;
  uVar1 = v_lam_flags_b;
  v_lam_flags_b = uVar1 | 0x400;
  return;
}


/* ---- disassembly ----
0c7b18  mov r4,#0x1
0c7b1a  mov 0xf812,r4
0c7b1e  bset 0xfd4c.0xa
0c7b20  rets
*/
