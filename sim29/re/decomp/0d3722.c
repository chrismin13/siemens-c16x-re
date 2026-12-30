// sens_ect_stall_hook @ 0d3722  (12 bytes)

/* Engine-stall hook (0ddcb2): resets substitute ECT model state 0xE314 = 0 and clears 0xFD74.4 */

void sens_ect_stall_hook(void)

{
  ushort uVar1;
  
  DAT_00d290 = 0;
  v_ect_model_state = 0;
  uVar1 = DAT_00fd74;
  DAT_00fd74 = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
0d3722  mov 0xd290,0xff1c
0d3726  movb 0xe314,0xff1c
0d372a  bclr 0xfd74.0x4
0d372c  rets
*/
