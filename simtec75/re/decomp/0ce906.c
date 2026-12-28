// cat_dewpoint_reset @ 0ce906  (36 bytes)

/* called by cat_temp_init/eng_stop_init_a/eng_crank_init: resets exhaust energy integrator
   0xE460..0xE464 and dew-point release flags 0xFD66.11..12 */

void cat_dewpoint_reset(void)

{
  ushort uVar1;
  ushort uVar2;
  
  DAT_00e460 = 0;
  v_cat_dew_energy_lo = 0;
  v_cat_dew_energy_hi = 0;
  uVar1 = v_ped_start_cat_flags & 0xe7ff;
  v_cat_dew_fac_front = 0x80;
  v_cat_dew_fac_rear = 0x80;
  uVar2 = v_ped_start_cat_flags & 0x2000;
  v_ped_start_cat_flags = uVar1;
  if (uVar2 != 0) {
    v_ped_start_cat_flags = uVar1 | 0x8000;
  }
  return;
}


/* ---- disassembly ----
0ce906  mov 0xe460,0xff1c
0ce90a  mov 0xe462,0xff1c
0ce90e  mov 0xe464,0xff1c
0ce912  bclr 0xfd66.0xb
0ce914  bclr 0xfd66.0xc
0ce916  movb RL1,#0x80
0ce91a  movb 0xcb4b,RL1
0ce91e  movb 0xcb4c,RL1
0ce922  jnb 0xfd66.0xd,0x0ce928
0ce926  bset 0xfd66.0xf
0ce928  LAB_0ce928: rets
*/
