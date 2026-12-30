// lam_o2_up_stall_init @ 0c75a4  (26 bytes)

/* Stall init (0c4ad8/0ddcb2): clears upstream O2 ready flags 0xFDB2.8/.11, 0xCEAA, stops 100 ms
   timers 5/6/7 (0xF810..0xF814) */

void lam_o2_up_stall_init(void)

{
  ushort uVar1;
  
  uVar1 = v_lam_sw_flags;
  v_lam_sw_flags = uVar1 & 0xfeff;
  uVar1 = v_lam_sw_flags;
  v_lam_sw_flags = uVar1 & 0xf7ff;
  DAT_00ceaa = 0;
  DAT_00f814 = 0;
  uVar1 = v_lam_flags_b;
  v_lam_flags_b = uVar1 & 0xfbff;
  DAT_00f812 = 0;
  DAT_00f810 = 0;
  uVar1 = v_lam_flags_b;
  v_lam_flags_b = uVar1 & 0xf7ff;
  return;
}


/* ---- disassembly ----
0c75a4  bclr 0xfdb2.0x8
0c75a6  bclr 0xfdb2.0xb
0c75a8  mov 0xceaa,0xff1c
0c75ac  mov 0xf814,0xff1c
0c75b0  bclr 0xfd4c.0xa
0c75b2  mov 0xf812,0xff1c
0c75b6  mov 0xf810,0xff1c
0c75ba  bclr 0xfd4c.0xb
0c75bc  rets
*/
