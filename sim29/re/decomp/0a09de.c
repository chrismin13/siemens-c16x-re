// io_main_rly_powerdown @ 0a09de  (4 bytes)

/* Power-down hook (sys_powerdown_hooks 0d1460): sets clean-powerdown flag 0xFDF4.6 so next boot can
   detect stuck-closed main relay */

void io_main_rly_powerdown(void)

{
  ushort uVar1;
  
  uVar1 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0a09de  bset 0xfdf4.0x6
0a09e0  rets
*/
