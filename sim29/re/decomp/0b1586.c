// obd_diag_inh_boot_clr @ 0b1586  (4 bytes)

/* Boot init (0b031c): clears OBD fault-recording inhibit flag 0xFD38.2 */

void obd_diag_inh_boot_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_ign_flags_a;
  v_ign_flags_a = uVar1 & 0xfffb;
  return;
}


/* ---- disassembly ----
0b1586  bclr 0xfd38.0x2
0b1588  rets
*/
