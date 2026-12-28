// fuel_start_adapt_kl15_off @ 0cf86e  (56 bytes)

/* saves scaled fuel level at key off (refuel detection) */

void fuel_start_adapt_kl15_off(void)

{
  undefined2 uVar1;
  
  if ((v_tps_start_flags & 4) != 0) {
    if (((DAT_00fd34 & 0x10) != 0) || (v_fuel_level_inst == 0x7f)) {
      v_tps_start_flags = v_tps_start_flags & 0xfff3;
      return;
    }
    v_tps_start_flags = v_tps_start_flags & 0xfffb;
    uVar1 = lib_div_u32_u16_rnd_sat(v_fuel_level_inst,0,c_fuel_lvl_div);
    v_fuel_lvl_scaled = lib_u16_to_u8_sat(uVar1);
    v_tps_start_flags = v_tps_start_flags | 8;
    v_fuel_lvl_saved = v_fuel_lvl_scaled;
  }
  return;
}


/* ---- disassembly ----
0cf86e  jnb 0xfd6a.0x2,0x0cf8a4
0cf872  bclr 0xfd6a.0x2
0cf874  jb 0xfd34.0x4,0x0cf882
0cf878  mov r12,0xd33e
0cf87c  cmp r12,#0x7f
0cf880  jmpr cc_NE,0x0cf886
0cf882  LAB_0cf882: bclr 0xfd6a.0x3
0cf884  rets
0cf886  LAB_0cf886: mov r12,0xd33e
0cf88a  mov r13,#0x0
0cf88c  movbz r14,0x1ba
0cf890  calls 0x0a4528
0cf894  mov r12,r4
0cf896  calls 0x0a4c94
0cf89a  movb 0xcb65,RL4
0cf89e  movb 0xcb66,RL4
0cf8a2  bset 0xfd6a.0x3
0cf8a4  LAB_0cf8a4: rets
*/
