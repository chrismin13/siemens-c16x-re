// can2_msgstate_clear @ 09bf4e  (22 bytes)

/* clears message states 0xCC58[7] and 0xFBE4 */

void can2_msgstate_clear(void)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    (&DAT_00cc58)[bVar1] = 0;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 7);
  v_can2_drv_state = 0;
  return;
}


/* ---- disassembly ----
09bf4e  movb RL1,#0x0
09bf50  LAB_09bf50: movb RL2,#0x0
09bf52  movbz r12,RL1
09bf54  movb [r12+#0xcc58],RL2
09bf58  addb RL1,#0x1
09bf5a  cmpb RL1,#0x7
09bf5c  jmpr cc_C,0x09bf50
09bf5e  mov 0xfbe4,0xff1c
09bf62  rets
*/
