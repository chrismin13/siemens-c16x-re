// alt_mon_boot_init @ 09dc08  (34 bytes)

/* Boot init (0dd90c) for Smart Charge ALT_MON processor: zeroes duty 0xE026/0xE027 & dual-stage
   filters 0xE41A/0xE41C, sets 0xE420=0x8000 & gain 0xE422=c_alt_gain_idle (0xF17D8) */

void alt_mon_boot_init(void)

{
  v_alt_mon_duty_filt = 0;
  v_alt_mon_duty_raw = 0;
  DAT_00e422 = DAT_0f17d8;
  DAT_00e41a = 0;
  DAT_00e41c = 0;
  DAT_00e420 = 0x8000;
  return;
}


/* ---- disassembly ----
09dc08  movb 0xe027,0xff1c
09dc0c  movb 0xe026,0xff1c
09dc10  mov r4,0x17d8
09dc14  mov 0xe422,r4
09dc18  mov 0xe41a,0xff1c
09dc1c  mov 0xe41c,0xff1c
09dc20  mov r5,#0x8000
09dc24  mov 0xe420,r5
09dc28  rets
*/
