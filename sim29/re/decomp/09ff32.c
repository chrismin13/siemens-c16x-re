// obd_inh_cam_kl15_clr @ 09ff32  (4 bytes)

/* KL15-on hook (0ddb62): clears cam-sensor diag inhibit 0xFD20.12 */

void obd_inh_cam_kl15_clr(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0xefff;
  return;
}


/* ---- disassembly ----
09ff32  bclr 0xfd20.0xc
09ff34  rets
*/
