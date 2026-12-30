// obd_inh_main_rly_drv @ 09ff28  (4 bytes)

/* Inhibit helper (0a09e2): clears main-relay smart-driver diag inhibit 0xFD20.5 */

void obd_inh_main_rly_drv(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
09ff28  bclr 0xfd20.0x5
09ff2a  rets
*/
