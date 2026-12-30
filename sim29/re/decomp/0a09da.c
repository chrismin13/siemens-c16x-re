// io_main_rly_kl15_off @ 0a09da  (4 bytes)

/* KL15-off hook (0ddc80): clears clean-powerdown flag 0xFDF4.6 */

void io_main_rly_kl15_off(void)

{
  ushort uVar1;
  
  uVar1 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0a09da  bclr 0xfdf4.0x6
0a09dc  rets
*/
