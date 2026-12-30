// cat_temp_stall_save @ 0d3386  (10 bytes)

/* Engine-stall hook (0ddcb2): latches current catalyst temperature 0xD262 -> warm-RAM 0xC36E for
   next soak cooldown */

void cat_temp_stall_save(void)

{
  undefined2 uVar1;
  
  uVar1 = DAT_00d262;
  v_cat_temp_at_stop = uVar1;
  return;
}


/* ---- disassembly ----
0d3386  mov r4,0xd262
0d338a  mov 0xc36e,r4
0d338e  rets
*/
