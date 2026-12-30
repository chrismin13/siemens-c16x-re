// misf_flywheel_nvm_clear @ 0cbcf2  (14 bytes)

/* NVM adapt clear (0dde54): clears 0xC354=0, sets unadapted flag 0xE798=1 and 0xFDF6.13 */

void misf_flywheel_nvm_clear(void)

{
  ushort uVar1;
  
  DAT_00c354 = 0;
  v_misf_flywheel_unadapt = 1;
  uVar1 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar1 | 0x2000;
  return;
}


/* ---- disassembly ----
0cbcf2  mov 0xc354,0xff1c
0cbcf6  movb RL4,#0x1
0cbcf8  movb 0xe798,RL4
0cbcfc  bset 0xfdf6.0xd
0cbcfe  rets
*/
