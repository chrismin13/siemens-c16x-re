// cru_state_reset @ 0b3ecc  (6 bytes)

/* clears 0xC7D8 = 0 */

void cru_state_reset(void)

{
  v_cru_state = 0;
  return;
}


/* ---- disassembly ----
0b3ecc  movb 0xc7d8,0xff1c
0b3ed0  rets
*/
