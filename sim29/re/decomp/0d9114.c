// tq_antistall_loss_init @ 0d9114  (10 bytes)

/* boot init (0dd90c): seeds v_tq_antistall_loss_filt (0xD3B0) = v_tq_loss (0xD376) */

void tq_antistall_loss_init(void)

{
  undefined2 uVar1;
  
  uVar1 = v_tq_loss;
  v_tq_antistall_loss = uVar1;
  return;
}


/* ---- disassembly ----
0d9114  mov r4,0xd376
0d9118  mov 0xd3b0,r4
0d911c  rets
*/
