// knk_adapt_nvm_zero @ 0c12a8  (16 bytes)

/* NVM cold-init hook (0ddec8): zeroes 4-cyl knock retard adaptation array 0xE790[0..3] */

void knk_adapt_nvm_zero(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    (&v_knk_adapt_ret)[uVar1] = 0;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  return;
}


/* ---- disassembly ----
0c12a8  mov r12,#0x0
0c12aa  LAB_0c12aa: movb RL4,#0x0
0c12ac  movb [r12+#0xe790],RL4
0c12b0  add r12,#0x1
0c12b2  cmp r12,#0x4
0c12b4  jmpr cc_C,0x0c12aa
0c12b6  rets
*/
