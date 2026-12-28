// air_adapt_nvm_prestore @ 0c49d4  (38 bytes)

/* NVM pre-store filter: averages additive/multiplicative air-path adaptations 0xD752/D754 with
   session-start copies 0xD710/D712 */

void air_adapt_nvm_prestore(void)

{
  v_air_adapt_add_nvm = (v_air_adapt_add_nvm >> 1) + (DAT_00d710 >> 1);
  v_air_adapt_mul_nvm = (v_air_adapt_mul_nvm >> 1) + (DAT_00d712 >> 1);
  return;
}


/* ---- disassembly ----
0c49d4  mov r12,0xd752
0c49d8  ashr r12,#0x1
0c49da  mov r13,0xd710
0c49de  ashr r13,#0x1
0c49e0  add r12,r13
0c49e2  mov 0xd752,r12
0c49e6  mov r13,0xd754
0c49ea  ashr r13,#0x1
0c49ec  mov r14,0xd712
0c49f0  ashr r14,#0x1
0c49f2  add r13,r14
0c49f4  mov 0xd754,r13
0c49f8  rets
*/
