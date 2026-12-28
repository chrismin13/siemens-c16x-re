// fuel_transient_comp_reset @ 0d4738  (68 bytes)

/* CORRECTS sens_e6b4_reset in 11_tq.tsv: engine stop: clears all transient compensation state, sets
   negative-hold counter 0xCBC9 = 255 */

void fuel_transient_comp_reset(void)

{
  v_fuel_tc_base_prev = 0;
  DAT_00fd76 = DAT_00fd76 & 0x7fff;
  v_fuel_tc_step = 0;
  v_fuel_tc_in_slow = 0;
  v_fuel_tc_in_fast = 0;
  v_fuel_tc_fast_x = 0;
  v_fuel_tc_slow_x = 0;
  v_fuel_tc_fast_frac = 0;
  v_fuel_tc_fast = 0;
  v_fuel_tc_slow_frac = 0;
  v_fuel_tc_slow = 0;
  v_fuel_tc_fast_out = 0;
  v_fuel_tc_slow_out = 0;
  v_fuel_tc_sum = 0;
  v_fuel_tc_neg_hold = 0xff;
  v_fuel_tc = 0;
  v_fuel_tc_adapt_fac = 0;
  return;
}


/* ---- disassembly ----
0d4738  mov 0xe6d2,0xff1c
0d473c  bclr 0xfd76.0xf
0d473e  mov 0xe6b6,0xff1c
0d4742  mov 0xe6ba,0xff1c
0d4746  mov 0xe6b8,0xff1c
0d474a  mov 0xe6bc,0xff1c
0d474e  mov 0xe6be,0xff1c
0d4752  mov 0xe6c0,0xff1c
0d4756  mov 0xe6c2,0xff1c
0d475a  mov 0xe6c4,0xff1c
0d475e  mov 0xe6c6,0xff1c
0d4762  mov 0xe6c8,0xff1c
0d4766  mov 0xe6ca,0xff1c
0d476a  mov 0xe6cc,0xff1c
0d476e  movb 0xcbc9,0xff1e
0d4772  mov 0xe6b4,0xff1c
0d4776  mov 0xe6d0,0xff1c
0d477a  rets
*/
