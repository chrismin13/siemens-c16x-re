// lam_o2_up_hyst_boot_init @ 0c7b40  (26 bytes)

/* Boot init (0dd90c): clears upstream O2 hysteresis switch state 0xCED6..0xCEDC */

void lam_o2_up_hyst_boot_init(void)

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
0c7b40  mov r4,#0xefff
0c7b44  and 0xcedc,r4
0c7b48  movb 0xced6,0xff1c
0c7b4c  mov 0xced8,0xff1c
0c7b50  movb 0xcedb,0xff1c
0c7b54  movb 0xceda,0xff1c
0c7b58  rets
*/
