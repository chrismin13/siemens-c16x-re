// fuel_soak_temp_stall_save @ 0d15e4  (18 bytes)

/* Engine-stall hook (0ddcb2): latches current ECT 0xE30E -> 0xC284 and IAT 0xE26A -> 0xC285 for
   next restart soak calc */

void fuel_soak_temp_stall_save(void)

{
  undefined1 uVar1;
  
  uVar1 = v_ect;
  v_ect_at_stop = uVar1;
  uVar1 = v_air_port_temp_cyl;
  v_iat_at_stop = uVar1;
  return;
}


/* ---- disassembly ----
0d15e4  movb RL4,0xe30e
0d15e8  movb 0xc284,RL4
0d15ec  movb RL5,0xe26a
0d15f0  movb 0xc285,RL5
0d15f4  rets
*/
