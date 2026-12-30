// knk_ic_gain_adapt_zero @ 0bfb22  (16 bytes)

/* NVM cold-init hook (0ddec8): zeroes 4-cyl knock IC gain adaptation offsets 0xE794[0..3] */

void knk_ic_gain_adapt_zero(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    (&v_knk_ic_gain_adapt)[uVar1] = 0;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  return;
}


/* ---- disassembly ----
0bfb22  mov r12,#0x0
0bfb24  LAB_0bfb24: movb RL4,#0x0
0bfb26  movb [r12+#0xe794],RL4
0bfb2a  add r12,#0x1
0bfb2c  cmp r12,#0x4
0bfb2e  jmpr cc_C,0x0bfb24
0bfb30  rets
*/
