// crk_diag_inhibit_kl15_init @ 0ab460  (10 bytes)

/* KL15-on init (0ddb62): clears CKP diagnostic inhibit flags 0xFD2C.7..10 */

void crk_diag_inhibit_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar1 & 0xfbff;
  uVar1 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar1 & 0xfdff;
  uVar1 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar1 & 0xfeff;
  uVar1 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar1 & 0xff7f;
  return;
}


/* ---- disassembly ----
0ab460  bclr 0xfd2c.0xa
0ab462  bclr 0xfd2c.0x9
0ab464  bclr 0xfd2c.0x8
0ab466  bclr 0xfd2c.0x7
0ab468  rets
*/
