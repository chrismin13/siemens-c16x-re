// lam_o2_up_hyst_crank_init @ 0c7b5a  (26 bytes)

/* Crank init (0ddd88): clears upstream O2 hysteresis switch state 0xCED6..0xCEDC */

void lam_o2_up_hyst_crank_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00cedc;
  DAT_00cedc = uVar1 & 0xefff;
  DAT_00ced6 = 0;
  DAT_00ced8 = 0;
  DAT_00cedb = 0;
  DAT_00ceda = 0;
  return;
}


/* ---- disassembly ----
0c7b5a  mov r4,#0xefff
0c7b5e  and 0xcedc,r4
0c7b62  movb 0xced6,0xff1c
0c7b66  mov 0xced8,0xff1c
0c7b6a  movb 0xcedb,0xff1c
0c7b6e  movb 0xceda,0xff1c
0c7b72  rets
*/
