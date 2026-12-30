// sens_vref_state_reset @ 0db242  (62 bytes)

/* helper (0dad9a/0dadf2): clears VREF flags 0xFD86.4..13, resets min/max trackers 0xE385..0xE388,
   seeds 0xE4EA/0xE4EC from ADC mux 0xF91A/0xF91C */

void sens_vref_state_reset(void)

{
  ushort uVar1;
  
  uVar1 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar1 & 0xfbff;
  uVar1 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar1 & 0xf7ff;
  uVar1 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar1 & 0xefff;
  uVar1 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar1 & 0xdfff;
  uVar1 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar1 & 0xfdff;
  uVar1 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar1 & 0xffef;
  uVar1 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar1 & 0xffdf;
  uVar1 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar1 & 0xff7f;
  uVar1 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar1 & 0xfeff;
  uVar1 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar1 & 0xffbf;
  DAT_00e385 = 0xff;
  DAT_00e386 = 0xff;
  DAT_00e387 = 0;
  DAT_00e388 = 0;
  uVar1 = DAT_00f91c;
  DAT_00e4ec = uVar1 & 0x3ff;
  uVar1 = DAT_00f91a;
  DAT_00e4ea = uVar1 & 0x3ff;
  return;
}


/* ---- disassembly ----
0db242  bclr 0xfd86.0xa
0db244  bclr 0xfd86.0xb
0db246  bclr 0xfd86.0xc
0db248  bclr 0xfd86.0xd
0db24a  bclr 0xfd86.0x9
0db24c  bclr 0xfd86.0x4
0db24e  bclr 0xfd86.0x5
0db250  bclr 0xfd86.0x7
0db252  bclr 0xfd86.0x8
0db254  bclr 0xfd86.0x6
0db256  movb 0xe385,0xff1e
0db25a  movb 0xe386,0xff1e
0db25e  movb 0xe387,0xff1c
0db262  movb 0xe388,0xff1c
0db266  mov r4,0xf91c
0db26a  and r4,#0x3ff
0db26e  mov 0xe4ec,r4
0db272  mov r5,0xf91a
0db276  and r5,#0x3ff
0db27a  mov 0xe4ea,r5
0db27e  ret
*/
