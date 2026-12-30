// io_starter_relay_kl15_off @ 0d263e  (6 bytes)

/* KL15-off hook (0ddc80): immediately de-energizes starter relay P2.10 and clears 0xFD72.4 */

void io_starter_relay_kl15_off(void)

{
  ushort uVar1;
  
  uVar1 = P2;
  P2 = uVar1 & 0xfbff;
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
0d263e  bclr 0xffc0.0xa
0d2640  bclr 0xfd72.0x4
0d2642  rets
*/
