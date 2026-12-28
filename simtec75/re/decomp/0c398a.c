// lam_p0170_delay_tick @ 0c398a  (34 bytes)

/* 1 s soft-timer callback (F670): decrement P0170 low-fuel delay D6B6 when FD52.7 set */

void lam_p0170_delay_tick(void)

{
  if ((v_lam_oil_flags & 0x80) == 0) {
    v_lam_p0170_lowfuel_tmr = c_lam_p0170_lowfuel_dly;
  }
  else if (v_lam_p0170_lowfuel_tmr != 0) {
    v_lam_p0170_lowfuel_tmr = v_lam_p0170_lowfuel_tmr + -1;
  }
  DAT_00f670 = 1;
  return;
}


/* ---- disassembly ----
0c398a  jnb 0xfd52.0x7,0x0c399c
0c398e  mov r12,0xd6b6
0c3992  cmp r12,#0x0
0c3994  jmpr cc_ULE,0x0c39a4
0c3996  add 0xd6b6,0xff1e
0c399a  jmpr cc_UC,0x0c39a4
0c399c  LAB_0c399c: mov r12,0x722
0c39a0  mov 0xd6b6,r12
0c39a4  LAB_0c39a4: mov r12,#0x1
0c39a6  mov 0xf670,r12
0c39aa  rets
*/
