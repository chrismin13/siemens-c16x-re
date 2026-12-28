// fuel_start_adapt_boot_init @ 0cf840  (28 bytes)

/* clears refuel-detection/start-adapt counters */

void fuel_start_adapt_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = v_tps_start_flags;
  v_temp_flags = v_temp_flags & 0x7fff;
  v_tps_start_flags = v_tps_start_flags & 0xfffc;
  v_start_adapt_segs = 0;
  v_start_adapt_period = 0xffff;
  if ((uVar1 & 8) == 0) {
    v_fuel_lvl_saved = v_fuel_lvl_scaled;
  }
  return;
}


/* ---- disassembly ----
0cf840  bclr 0xfd68.0xf
0cf842  bclr 0xfd6a.0x0
0cf844  bclr 0xfd6a.0x1
0cf846  mov 0xe484,0xff1c
0cf84a  mov 0xe486,0xff1e
0cf84e  jb 0xfd6a.0x3,0x0cf85a
0cf852  movb RL1,0xcb65
0cf856  movb 0xcb66,RL1
0cf85a  LAB_0cf85a: rets
*/
