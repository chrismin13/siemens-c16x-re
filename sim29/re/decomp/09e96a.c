// alt_temp_nvm_clear @ 09e96a  (18 bytes)

/* NVM adapt-clear hook (0dde54): resets NVM ambient temp 0xC294=c_amb_temp_dflt (0xF1F1E, 25 C) and
   NVM battery temp 0xC296=c_batt_temp_dflt (0xF1F2C, 20 C) */

void alt_temp_nvm_clear(void)

{
  v_nvm_batt_temp_u16 = c_batt_temp_dflt;
  v_nvm_amb_temp_u16 = c_amb_temp_dflt;
  return;
}


/* ---- disassembly ----
09e96a  mov r4,0x1f2c
09e96e  mov 0xc296,r4
09e972  mov r5,0x1f1e
09e976  mov 0xc294,r5
09e97a  rets
*/
