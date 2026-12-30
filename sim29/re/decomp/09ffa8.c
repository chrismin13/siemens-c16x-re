// obd_inh_ubatt_copy_a @ 09ffa8  (6 bytes)

/* Inhibit helper (0a86a4): copies Ubatt fault 0xFD86.3 into 0xFD26.14 */

void obd_inh_ubatt_copy_a(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_fan_flags_fd26;
  uVar3 = v_sens_pwr_flags;
  uVar2 = v_fan_flags_fd26;
  v_fan_flags_fd26 = uVar2 & 0xbfff | ((uVar3 & 8) >> 3) << 0xe;
  return;
}


/* ---- disassembly ----
09ffa8  bmov 0xfd26.0xe,0xfd86.0x3
09ffac  rets
*/
