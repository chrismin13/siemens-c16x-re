// amb_temp_eng_stop @ 09ee84  (10 bytes)

/* Engine-stop hook (0ddcb2): saves validated ambient temperature v_amb_temp (0xE02F) into NVM
   0xC201 */

void amb_temp_eng_stop(void)

{
  undefined1 uVar1;
  
  uVar1 = v_amb_temp;
  v_nvm_amb_temp_u8 = uVar1;
  return;
}


/* ---- disassembly ----
09ee84  movb RL4,0xe02f
09ee88  movb 0xc201,RL4
09ee8c  rets
*/
