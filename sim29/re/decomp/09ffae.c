// obd_inh_ubatt_copy_b @ 09ffae  (6 bytes)

/* Inhibit helper (0a86a4): copies Ubatt fault 0xFD86.3 into 0xFD26.15 */

void obd_inh_ubatt_copy_b(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_fan_flags_fd26;
  uVar3 = v_sens_pwr_flags;
  uVar2 = v_fan_flags_fd26;
  v_fan_flags_fd26 = uVar2 & 0x7fff | ((uVar3 & 8) >> 3) << 0xf;
  return;
}


/* ---- disassembly ----
09ffae  bmov 0xfd26.0xf,0xfd86.0x3
09ffb2  rets
*/
