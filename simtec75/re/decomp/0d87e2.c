// lam_o2_down_diag_clear @ 0d87e2  (18 bytes)

/* Clears the four status bits of the rear O2 sensor signal in 0xF4F6 and its two counters 0xCBF7
   and 0xCBF8. Called at 0d7bb0 */

void lam_o2_down_diag_clear(void)

{
  DAT_00f4f6 = DAT_00f4f6 & 0xfff0;
  DAT_00cbf8 = 0;
  DAT_00cbf7 = 0;
  return;
}


/* ---- disassembly ----
0d87e2  mov r12,#0xfff0
0d87e6  and 0xf4f6,r12
0d87ea  movb 0xcbf8,0xff1c
0d87ee  movb 0xcbf7,0xff1c
0d87f2  rets
*/
