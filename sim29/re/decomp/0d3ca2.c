// fuel_task_seg_coord @ 0d3ca2  (48 bytes)

/* Segment (task 0x0B 0d2776) synchronous fuel coordinator: calls 0c9c4e, warmup 0d49d6, 0dc790,
   hot-soak decay 0d4308, afterstart 0d3bba, 0d419e, 0c9a96, main ti 0d40ec, ticks 0d399c, EOI
   0d4366 */

void fuel_task_seg_coord(void)

{
  ushort uVar1;
  
  fuel_base_mass_calc();
  fuel_warmup_seg_calc();
  fuel_transient_comp();
  fuel_hotsoak_decay_seg();
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) != 0) {
    fuel_afterstart_decay_seg();
    fuel_hotsoak_afterstart_end();
    fuel_mass_calc();
    fuel_main_ti_calc();
    fuel_ti_to_ticks();
    fuel_eoi_angle_calc();
  }
  FUN_0001bc();
  return;
}


/* ---- disassembly ----
0d3ca2  calls 0x0c9c4e
0d3ca6  calls 0x0d49d6
0d3caa  calls 0x0dc790
0d3cae  calls 0x0d4308
0d3cb2  jnb 0xfd30.0xf,0x0d3cce
0d3cb6  calls 0x0d3bba
0d3cba  calls 0x0d419e
0d3cbe  calls 0x0c9a96
0d3cc2  calls 0x0d40ec
0d3cc6  calls 0x0d399c
0d3cca  calls 0x0d4366
0d3cce  LAB_0d3cce: trap #0x0001bc
0d3cd0  rets
*/
