// obd_ubatt_low_kl15_init @ 09c070  (14 bytes)

/* KL15-on init (0ddb62): clears low-Ubatt OBD inhibit flags 0xFD10.13/.14 and timers 0xC8B0/0xC8B2
    */

void obd_ubatt_low_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xdfff;
  DAT_00c8b0 = 0;
  DAT_00c8b2 = 0;
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xbfff;
  return;
}


/* ---- disassembly ----
09c070  bclr 0xfd10.0xd
09c072  mov 0xc8b0,0xff1c
09c076  mov 0xc8b2,0xff1c
09c07a  bclr 0xfd10.0xe
09c07c  rets
*/
