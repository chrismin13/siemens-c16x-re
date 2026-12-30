// thr_adapt_warmram_ok @ 0d5198  (8 bytes)

/* Warm-RAM valid hook (0ddf12): marks ETC NVM adaptation valid (sets 0xFD7A.12, clears 0xFD78.14 &
   0xFD7A.13) */

void thr_adapt_warmram_ok(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd7a;
  DAT_00fd7a = uVar1 | 0x1000;
  uVar1 = DAT_00fd78;
  DAT_00fd78 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd7a;
  DAT_00fd7a = uVar1 & 0xdfff;
  return;
}


/* ---- disassembly ----
0d5198  bset 0xfd7a.0xc
0d519a  bclr 0xfd78.0xe
0d519c  bclr 0xfd7a.0xd
0d519e  rets
*/
