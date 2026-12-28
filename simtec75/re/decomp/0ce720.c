// tq_task_81_demand @ 0ce720  (82 bytes)

/* task 0x81 (10 ms Q2, Toggles 0xFD66.9!): odd 20ms: ac_switch_on_reserve/0c4cc8; even 20ms:
   idle_i_ctrl, tq_pedal_demand, cruise_maxsel, flare; 40ms alt: tq_max_calc / tq_mon_prelimit */

void tq_task_81_demand(void)

{
  if ((v_ped_start_cat_flags & 0x200) == 0) {
    idle_adapt_rpm_scale();
    idle_i_ctrl();
    tq_easytronic_creep();
    tq_loss_model();
    tq_pedal_demand();
    tq_demand_cruise_maxsel();
    tq_target_from_demand();
    cam_flush_hook();
    drv_flare_detect();
    fuel_start_adapt_lowbatt();
    if ((v_ped_start_cat_flags & 0x400) == 0) {
      tq_max_calc();
    }
    else {
      tq_mon_prelimit();
      obd_tq_prelimit_fault();
    }
    v_ped_start_cat_flags =
         v_ped_start_cat_flags & 0xfbff | ((v_ped_start_cat_flags & 0x400) >> 10 ^ 1) << 10;
  }
  else {
    ac_switch_on_reserve();
    air_upstream_pres_calc();
  }
  v_ped_start_cat_flags =
       v_ped_start_cat_flags & 0xfdff | ((v_ped_start_cat_flags & 0x200) >> 9 ^ 1) << 9;
  return;
}


/* ---- disassembly ----
0ce720  jnb 0xfd66.0x9,0x0ce72e
0ce724  calls 0x0d2366
0ce728  calls 0x0c4cc8
0ce72c  jmpr cc_UC,0x0ce76c
0ce72e  LAB_0ce72e: calls 0x0bb506
0ce732  calls 0x0bb8d2
0ce736  calls 0x0d2c24
0ce73a  calls 0x0d3634
0ce73e  calls 0x0d0814
0ce742  calls 0x0d2220
0ce746  calls 0x0d0bde
0ce74a  calls 0x0c0c3a
0ce74e  calls 0x0b5368
0ce752  calls 0x0ab298
0ce756  jnb 0xfd66.0xa,0x0ce764
0ce75a  calls 0x0d0ef2
0ce75e  calls 0x0d104e
0ce762  jmpr cc_UC,0x0ce768
0ce764  LAB_0ce764: calls 0x0cff9a
0ce768  LAB_0ce768: bxor 0xfd66.0xa,0xfd1e.0x0
0ce76c  LAB_0ce76c: bxor 0xfd66.0x9,0xfd1e.0x0
0ce770  rets
*/
