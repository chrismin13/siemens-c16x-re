// ac_press_autodetect_reset @ 0a4e4c  (6 bytes)

/* Called from 09b054: clears ACPS autodetect flags 0xFD22.4 and 0xFD22.5 */

void ac_press_autodetect_reset(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar1 & 0xffef;
  uVar1 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
0a4e4c  bclr 0xfd22.0x4
0a4e4e  bclr 0xfd22.0x5
0a4e50  rets
*/
