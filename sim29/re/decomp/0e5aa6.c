// nvm_blk1_default_init @ 0e5aa6  (1 bytes)

/* GAP function (init callback for EEPROM block 1 at 0x909BA): sets 0xD52E = 0xA5 or 0x00 depending
   on 0xFDF8.4 and cal 0xF2279 */

void nvm_blk1_default_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdf8;
  if (((uVar1 & 0x200) != 0) && (DAT_0f2279 == '\0')) {
    v_kwp_sec_lock_ram = 0xa5;
    return;
  }
  v_kwp_sec_lock_ram = 0xff;
  return;
}


/* ---- disassembly ----
*/
