// lam_o2_down_diag_clr2 @ 0d8772  (10 bytes)

/* Clears the four status bits of the rear O2 sensor signal (rich, lean, switched, ready) in 0xF4F6.
   Called at 0d7be8 */

void lam_o2_down_diag_clr2(void)

{
  DAT_00f4f6 = DAT_00f4f6 & 0xfff0;
  return;
}


/* ---- disassembly ----
0d8772  mov r12,#0xfff0
0d8776  and 0xf4f6,r12
0d877a  rets
*/
