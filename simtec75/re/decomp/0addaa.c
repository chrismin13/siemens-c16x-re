// diag_comm_enable @ 0addaa  (12 bytes)

/* end of $28 DisableNormalCommunication: clears 0xFD02.15 and reloads lost-comm monitor delay
   0xF642 = c_can_lostcomm_delay (0x7032F = 30) */

void diag_comm_enable(void)

{
  DAT_00fd02 = DAT_00fd02 & 0x7fff;
  DAT_00f642 = (ushort)c_can_lostcomm_delay;
  return;
}


/* ---- disassembly ----
0addaa  bclr 0xfd02.0xf
0addac  movbz r12,0x32f
0addb0  mov 0xf642,r12
0addb4  rets
*/
