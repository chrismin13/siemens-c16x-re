// lam_ratio_init @ 0da5b0  (14 bytes)

/* init: 0xE74E = 0x400 (lambda 1.0), 0xCC0C = 0xFF (open-loop timeout inactive) */

void lam_ratio_init(void)

{
  v_lam_w = 0x400;
  v_lam_hold_cnt = 0xff;
  return;
}


/* ---- disassembly ----
0da5b0  mov r12,#0x400
0da5b4  mov 0xe74e,r12
0da5b8  movb 0xcc0c,0xff1e
0da5bc  rets
*/
