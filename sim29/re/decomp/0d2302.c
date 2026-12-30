// cru_tq_if_wakeup_init @ 0d2302  (10 bytes)

/* KL15-on init (0ddb62): clears cruise inhibit flags 0xFD70.5/.6 and resets startup delay counter
   0xE2FA = 0 */

void cru_tq_if_wakeup_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd70;
  DAT_00fd70 = uVar1 & 0xffdf;
  uVar1 = DAT_00fd70;
  DAT_00fd70 = uVar1 & 0xffbf;
  DAT_00e2fa = 0;
  return;
}


/* ---- disassembly ----
0d2302  bclr 0xfd70.0x5
0d2304  bclr 0xfd70.0x6
0d2306  movb 0xe2fa,0xff1c
0d230a  rets
*/
