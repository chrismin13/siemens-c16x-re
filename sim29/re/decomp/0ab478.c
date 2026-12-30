// crk_diag_inhibit_adc_sync @ 0ab478  (6 bytes)

/* Called by crk_diag_1ms_adc_pp 0ab30c: propagates supply/crank inhibit 0xFDF4.7 into CKP ADC diag
   inhibit flag 0xFD2C.10 */

void crk_diag_inhibit_adc_sync(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_mon_flags_fd2c;
  uVar3 = v_sys_cfg_flags;
  uVar2 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar2 & 0xfbff | ((uVar3 & 0x80) >> 7) << 10;
  return;
}


/* ---- disassembly ----
0ab478  bmov 0xfd2c.0xa,0xfdf4.0x7
0ab47c  rets
*/
