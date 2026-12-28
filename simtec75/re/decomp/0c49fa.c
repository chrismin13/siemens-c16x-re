// air_adapt_nvm_postload @ 0c49fa  (18 bytes)

/* NVM post-load hook: snapshots restored air-path adaptations 0xD752/D754 into 0xD710/D712 */

void air_adapt_nvm_postload(void)

{
  DAT_00d710 = v_air_adapt_add_nvm;
  DAT_00d712 = v_air_adapt_mul_nvm;
  return;
}


/* ---- disassembly ----
0c49fa  mov r12,0xd752
0c49fe  mov 0xd710,r12
0c4a02  mov r13,0xd754
0c4a06  mov 0xd712,r13
0c4a0a  rets
*/
