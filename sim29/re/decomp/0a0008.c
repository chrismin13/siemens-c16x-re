// gear_nvm_clear @ 0a0008  (4 bytes)

/* NVM adapt-clear hook (0dde54): clears automatic-transmission detected flag 0xFDF4.3 */

void gear_nvm_clear(void)

{
  ushort uVar1;
  
  uVar1 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar1 & 0xfff7;
  return;
}


/* ---- disassembly ----
0a0008  bclr 0xfdf4.0x3
0a000a  rets
*/
