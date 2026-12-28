// tq_loss_calc @ 0d35fe  (54 bytes)

/* called by 0ce772 (10 ms Q2): calls 0affe6 (0xE4BC) and 0d0c38 (0xE4EC), sums 0xE654 = 0xE64E +
   0xE4BC + 0xE4EC, clamps 0xE646 = max(0xE656 floor, 0xE654) */

void tq_loss_calc(void)

{
  tq_load_sum();
  tq_loss_cam_calc();
  v_tq_loss_sum = lib_add3_sat_s16(v_tq_loss_raw,v_tq_load_sum,v_tq_loss_aux);
  v_tq_loss = v_tq_loss_floor;
  if (v_tq_loss_floor <= v_tq_loss_sum) {
    v_tq_loss = v_tq_loss_sum;
  }
  return;
}


/* ---- disassembly ----
0d35fe  calls 0x0affe6
0d3602  calls 0x0d0c38
0d3606  mov r12,0xe64e
0d360a  mov r13,0xe4bc
0d360e  mov r14,0xe4ec
0d3612  calls 0x0a432e
0d3616  mov 0xe654,r4
0d361a  mov r12,0xe656
0d361e  cmp r12,0xe654
0d3622  jmpr cc_SLE,0x0d362a
0d3624  mov r12,0xe656
0d3628  jmpr cc_UC,0x0d362e
0d362a  LAB_0d362a: mov r12,0xe654
0d362e  LAB_0d362e: mov 0xe646,r12
0d3632  rets
*/
