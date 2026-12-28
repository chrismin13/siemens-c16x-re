// lam_adapt_mult_clear @ 0d7a74  (12 bytes)

/* clears rear-O2 P trim +0x50 and flags 0xFDBA.4/.7 */

void lam_adapt_mult_clear(short param_1)

{
  *(undefined2 *)((uint3)(param_1 + 0x50U & 0x3fff) + 0x70000) = 0;
  v_cat_purge_flags = v_cat_purge_flags & 0xff6f;
  return;
}


/* ---- disassembly ----
0d7a74  mov r13,#0x0
0d7a76  mov [r12+#0x50],r13
0d7a7a  bclr 0xfdba.0x4
0d7a7c  bclr 0xfdba.0x7
0d7a7e  ret
*/
