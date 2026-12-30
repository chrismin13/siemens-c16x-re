// cat_heat_state_reset @ 0a7968  (34 bytes)

/* Resets catalyst-heating SM states 0xE0C2/0xE0C3, flags 0xFD24.11..15 & 0xFD26.0, timers
   0xC972/0xC974, then calls cat_heat_sm_100ms 0a7750 */

void cat_heat_state_reset(void)

{
  ushort uVar1;
  
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 & 0xdfff;
  v_cat_heat_wu_st = 0;
  v_cat_heat_sm_st = 0;
  uVar1 = v_fan_flags_fd26;
  v_fan_flags_fd26 = uVar1 & 0xfffe;
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 & 0xefff;
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 & 0xf7ff;
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 & 0xbfff;
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 & 0x7fff;
  v_cat_heat_t_ph1 = 0;
  v_cat_heat_t_max = 0;
  cat_heat_sm_100ms();
  return;
}


/* ---- disassembly ----
0a7968  bclr 0xfd24.0xd
0a796a  movb 0xe0c2,0xff1c
0a796e  movb 0xe0c3,0xff1c
0a7972  bclr 0xfd26.0x0
0a7974  bclr 0xfd24.0xc
0a7976  bclr 0xfd24.0xb
0a7978  bclr 0xfd24.0xe
0a797a  bclr 0xfd24.0xf
0a797c  mov 0xc972,0xff1c
0a7980  mov 0xc974,0xff1c
0a7984  calls 0x0a7750
0a7988  ret
*/
