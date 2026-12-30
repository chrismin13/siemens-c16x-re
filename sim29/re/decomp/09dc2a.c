// alt_mon_kl15_init @ 09dc2a  (26 bytes)

/* KL15-on init (0ddb62) for Smart Charge ALT_MON processor: resets 0xE026/0xE027, 0xE41A/0xE41C=0,
   0xE420=0x8000 */

void alt_mon_kl15_init(void)

{
  v_alt_mon_duty_filt = 0;
  v_alt_mon_duty_raw = 0;
  DAT_00e41a = 0;
  DAT_00e41c = 0;
  DAT_00e420 = 0x8000;
  return;
}


/* ---- disassembly ----
09dc2a  movb 0xe027,0xff1c
09dc2e  movb 0xe026,0xff1c
09dc32  mov 0xe41a,0xff1c
09dc36  mov 0xe41c,0xff1c
09dc3a  mov r4,#0x8000
09dc3e  mov 0xe420,r4
09dc42  rets
*/
