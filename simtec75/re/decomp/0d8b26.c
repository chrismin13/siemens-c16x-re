// lam_heater_diag_clear @ 0d8b26  (18 bytes)

/* Clears the status bits of the front O2 sensor signal (low byte of 0xF4C8), its start delay 0xCBF9
   and both 'O2 ready' flags FD7E.6 and FD7E.7. Called at 0d7bb0 */

void lam_heater_diag_clear(void)

{
  DAT_00f4c8 = DAT_00f4c8 & 0xff00;
  v_o2_heat_tmr = 0;
  v_eng_flags3 = v_eng_flags3 & 0xff3f;
  return;
}


/* ---- disassembly ----
0d8b26  mov r12,#0xff00
0d8b2a  and 0xf4c8,r12
0d8b2e  bclr 0xfd7e.0x6
0d8b30  movb 0xcbf9,0xff1c
0d8b34  bclr 0xfd7e.0x7
0d8b36  rets
*/
