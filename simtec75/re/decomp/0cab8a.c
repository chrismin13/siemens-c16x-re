// misf_init @ 0cab8a  (20 bytes)

/* sets startup skip 0xCB03=9, zeroes 0xE3D0, sets 0xFD64.0 if 0xE3CE == 0 */

void misf_init(void)

{
  v_misf_start_skip = 9;
  v_misf_wheel_corr = 0;
  if (v_misf_adapt_rem == 0) {
    v_misf_ols_ped_flags = v_misf_ols_ped_flags | 1;
  }
  return;
}


/* ---- disassembly ----
0cab8a  movb RL1,#0x9
0cab8c  movb 0xcb03,RL1
0cab90  mov 0xe3d0,0xff1c
0cab94  mov r12,0xe3ce
0cab98  jmpr cc_NE,0x0cab9c
0cab9a  bset 0xfd64.0x0
0cab9c  LAB_0cab9c: rets
*/
