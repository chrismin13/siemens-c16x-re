// obd_warmup_inh_boot_clr @ 0b158a  (4 bytes)

/* Boot init (0b031c): clears warm-up cycle inhibit flag 0xFD38.3 */

void obd_warmup_inh_boot_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_ign_flags_a;
  v_ign_flags_a = uVar1 & 0xfff7;
  return;
}


/* ---- disassembly ----
0b158a  bclr 0xfd38.0x3
0b158c  rets
*/
