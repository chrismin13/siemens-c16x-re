// cool_fan_nvm_powerdown @ 0a7a56  (18 bytes)

/* Powerdown hook (0d1460): saves 0xE092/0xE093 back to NVM 0xC2B2/0xC2B3 */

void cool_fan_nvm_powerdown(void)

{
  undefined1 uVar1;
  
  uVar1 = v_ccp_resume_flag;
  v_fan_nvm_flag = uVar1;
  uVar1 = DAT_00e093;
  v_fan_nvm_cnt = uVar1;
  return;
}


/* ---- disassembly ----
0a7a56  movb RL4,0xe092
0a7a5a  movb 0xc2b2,RL4
0a7a5e  movb RL5,0xe093
0a7a62  movb 0xc2b3,RL5
0a7a66  rets
*/
