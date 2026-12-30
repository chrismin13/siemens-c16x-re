// fuel_crank_prime_clr @ 0d46a0  (4 bytes)

/* Crank-to-run hook (0dde06): clears crank-prime multiplier flag 0xFD76.13 */

void fuel_crank_prime_clr(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0xdfff;
  return;
}


/* ---- disassembly ----
0d46a0  bclr 0xfd76.0xd
0d46a2  rets
*/
