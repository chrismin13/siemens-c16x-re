// fuel_crank_prime_set @ 0d469c  (4 bytes)

/* Crank-start hook (0ddd88): sets crank-prime multiplier flag 0xFD76.13 */

void fuel_crank_prime_set(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 | 0x2000;
  return;
}


/* ---- disassembly ----
0d469c  bset 0xfd76.0xd
0d469e  rets
*/
