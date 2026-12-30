// cool_fan_soak_reset @ 0a7a74  (16 bytes)

/* Engine-stop hook (0ddcb2): clears IAT heat-soak fan demand 0xE0DE/DF/E0 and enable bit 0xFD26.13
    */

void cool_fan_soak_reset(void)

{
  ushort uVar1;
  
  DAT_00e0e0 = 0;
  uVar1 = v_fan_flags_fd26;
  v_fan_flags_fd26 = uVar1 & 0xdfff;
  v_fan_dem_soak = 0;
  DAT_00e0df = 0;
  return;
}


/* ---- disassembly ----
0a7a74  movb 0xe0e0,0xff1c
0a7a78  bclr 0xfd26.0xd
0a7a7a  movb 0xe0de,0xff1c
0a7a7e  movb 0xe0df,0xff1c
0a7a82  rets
*/
