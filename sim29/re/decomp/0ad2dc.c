// eng_cold_delay_dec @ 0ad2dc  (28 bytes)

/* Called by 0acd88: decrements post-start cold overrun delay counter 0xCA76, loads normal 0xF1CD7
   -> 0xE119 on expiry */

void eng_cold_delay_dec(void)

{
  short sVar1;
  
  sVar1 = DAT_00ca76;
  if ((sVar1 != 0) && (DAT_00ca76 = sVar1 + -1, sVar1 + -1 == 0)) {
    DAT_00e119 = DAT_0f1cd7;
  }
  return;
}


/* ---- disassembly ----
0ad2dc  mov r4,0xca76
0ad2e0  cmp r4,#0x0
0ad2e2  jmpr cc_EQ,0x0ad2f6
0ad2e4  sub r4,#0x1
0ad2e6  mov 0xca76,r4
0ad2ea  cmp r4,#0x0
0ad2ec  jmpr cc_NE,0x0ad2f6
0ad2ee  movb RL4,0x1cd7
0ad2f2  movb 0xe119,RL4
0ad2f6  LAB_0ad2f6: rets
*/
