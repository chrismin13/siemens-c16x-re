// fuel_start_adapt_seg @ 0cf8a6  (192 bytes)

/* per segment: clean-start eligibility, fuel level, segment count and period */

void fuel_start_adapt_seg(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  if ((((((((v_crk_flags2 & 8) == 0) && ((v_crk_flags2 & 4) == 0)) && ((v_air_flags & 0x10) == 0))
        && ((((v_air_sens_flags & 0x400) == 0 &&
             (uVar1 = obd_fault_get_entry_ptr(7),
             *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\0')) &&
            (((DAT_00fda0 & 0x20) == 0 &&
             (((DAT_00fda0 & 0x4000) == 0 && ((DAT_00fda0 & 0x8000) == 0)))))))) &&
       ((DAT_00fda2 & 1) == 0)) &&
      ((((DAT_00fda2 & 2) == 0 && ((DAT_00fda0 & 0x400) == 0)) && ((DAT_00fda0 & 0x800) == 0)))) &&
     ((((DAT_00fda0 & 0x1000) == 0 && ((DAT_00fda0 & 0x2000) == 0)) && (v_pedal_pos == '\0')))) {
    v_temp_flags = v_temp_flags & 0x7fff;
  }
  else {
    v_temp_flags = v_temp_flags | 0x8000;
  }
  if (((v_eng_flags2 & 0x40) == 0) && ((v_tps_start_flags & 1) == 0)) {
    v_tps_start_flags = v_tps_start_flags & 0xfffe;
  }
  else {
    v_tps_start_flags = v_tps_start_flags | 1;
  }
  if (((((v_tps_start_flags & 8) == 0) || ((DAT_00fd34 & 0x10) != 0)) || (v_fuel_level_inst == 0x7f)
      ) || ((DAT_00fda0 & 4) != 0)) {
    v_fuel_lvl_scaled = v_fuel_lvl_saved;
  }
  else {
    uVar2 = lib_div_u32_u16_rnd_sat(0,c_fuel_lvl_div);
    v_fuel_lvl_scaled = lib_u16_to_u8_sat(uVar2);
  }
  v_start_adapt_period =
       (ushort)((uint)v_misf_seg_period_corr * 0xaa3) >> 0xe |
       (short)((uint)v_misf_seg_period_corr * 0xaa3 >> 0x10) << 2;
  if (v_start_adapt_segs != -1) {
    v_start_adapt_segs = v_start_adapt_segs + 1;
  }
  return;
}


/* ---- disassembly ----
0cf8a6  jb 0xfd8e.0x3,0x0cf8ee
0cf8aa  jb 0xfd8e.0x2,0x0cf8ee
0cf8ae  jb 0xfd54.0x4,0x0cf8ee
0cf8b2  jb 0xfd56.0xa,0x0cf8ee
0cf8b6  mov r12,#0x7
0cf8b8  calls 0x0b7484
0cf8bc  movb RL1,[r4]
0cf8be  cmpb RL1,#0x0
0cf8c0  jmpr cc_UGT,0x0cf8ee
0cf8c2  jb 0xfda0.0x5,0x0cf8ee
0cf8c6  jb 0xfda0.0xe,0x0cf8ee
0cf8ca  jb 0xfda0.0xf,0x0cf8ee
0cf8ce  jb 0xfda2.0x0,0x0cf8ee
0cf8d2  jb 0xfda2.0x1,0x0cf8ee
0cf8d6  jb 0xfda0.0xa,0x0cf8ee
0cf8da  jb 0xfda0.0xb,0x0cf8ee
0cf8de  jb 0xfda0.0xc,0x0cf8ee
0cf8e2  jb 0xfda0.0xd,0x0cf8ee
0cf8e6  movb RL1,0xcb35
0cf8ea  cmpb RL1,#0x0
0cf8ec  jmpr cc_ULE,0x0cf8f2
0cf8ee  LAB_0cf8ee: bset 0xfd68.0xf
0cf8f0  jmpr cc_UC,0x0cf8f4
0cf8f2  LAB_0cf8f2: bclr 0xfd68.0xf
0cf8f4  LAB_0cf8f4: jb 0xfdc2.0x6,0x0cf8fc
0cf8f8  jnb 0xfd6a.0x0,0x0cf900
0cf8fc  LAB_0cf8fc: bset 0xfd6a.0x0
0cf8fe  jmpr cc_UC,0x0cf902
0cf900  LAB_0cf900: bclr 0xfd6a.0x0
0cf902  LAB_0cf902: jnb 0xfd6a.0x3,0x0cf92e
0cf906  jb 0xfd34.0x4,0x0cf92e
0cf90a  mov r12,0xd33e
0cf90e  cmp r12,#0x7f
0cf912  jmpr cc_EQ,0x0cf92e
0cf914  jb 0xfda0.0x2,0x0cf92e
0cf918  mov r13,#0x0
0cf91a  movbz r14,0x1ba
0cf91e  calls 0x0a4528
0cf922  mov r12,r4
0cf924  calls 0x0a4c94
0cf928  movb 0xcb65,RL4
0cf92c  jmpr cc_UC,0x0cf936
0cf92e  LAB_0cf92e: movb RL1,0xcb66
0cf932  movb 0xcb65,RL1
0cf936  LAB_0cf936: mov r12,0xe3aa
0cf93a  mov r14,#0xaa3
0cf93e  mulu r12,r14
0cf940  mov r13,0xfe0c
0cf944  mov r12,0xfe0e
0cf948  mov r15,r13
0cf94a  shr r12,#0xe
0cf94c  shr r13,#0xe
0cf94e  shl r15,#0x2
0cf950  or r12,r15
0cf952  mov 0xe486,r12
0cf956  mov r13,0xe484
0cf95a  cmp r13,#0xffff
0cf95e  jmpr cc_NC,0x0cf964
0cf960  sub 0xe484,0xff1e
0cf964  LAB_0cf964: rets
*/
