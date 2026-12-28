// lam_fuel_trim_diag @ 0c36f8  (148 bytes)

/* task 0x26: P0170 monitor (id 0x74 sym 1=lean clamp +0x6A<0x70882, sym 2=rich clamp +0x6A>0x70884)
   gated on 0xFDB6.4+.15, ECT>0x70383 (84.8 C) */

void lam_fuel_trim_diag(void)

{
  char cVar1;
  
  cVar1 = '\0';
  if ((((((v_eng_flags3 & 0x20) == 0) && ((DAT_00e336 & 0x10) == 0)) && ((v_lam_cl_flags & 1) != 0))
      && (((c_lam_p0170_cool_min < v_ect && ((DAT_00fda4 & 4) == 0)) &&
          (((v_flt_present_bits & 0x10) == 0 &&
           (((v_flt_present_bits & 0x20) == 0 && ((v_eng_flags3 & 0x20) == 0)))))))) &&
     ((DAT_00fdaa & 0x4000) == 0)) {
    if (((v_lam_cl_flags & 0x10) != 0) && ((v_lam_cl_flags & 0x8000) != 0)) {
      if (((v_lam_cl_flags & 4) == 0) ||
         (c_o2_up_hi_thr <= *(ushort *)((uint3)(v_lam_obj_ptr + 0x6aU & 0x3fff) + 0x70000))) {
        if (((v_lam_cl_flags & 8) != 0) &&
           (c_o2_up_lo_thr < *(ushort *)((uint3)(v_lam_obj_ptr + 0x6aU & 0x3fff) + 0x70000))) {
          cVar1 = '\x02';
        }
      }
      else {
        cVar1 = '\x01';
      }
    }
    if (cVar1 == '\0') {
      obd_fuel_sys1_mon_done();
    }
    if ((v_eng_flags3 & 0x20) == 0) {
      if ((((v_idle_revlim_flags & 0x8000) == 0) || (cVar1 == '\0')) ||
         (v_lam_p0170_lowfuel_tmr == 0)) {
        obd_fault_report(0x74,cVar1);
        DAT_00fdac = DAT_00fdac & 0xffef | ((v_flt_status_tmp & 2) >> 1) << 4;
        v_lam_oil_flags = v_lam_oil_flags & 0xff7f;
      }
      else {
        v_lam_oil_flags = v_lam_oil_flags | 0x80;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0c36f8  mov [-r0],r6
0c36fa  mov r12,0xf5ec
0c36fe  movb RL6,#0x0
0c3700  jb 0xfd7e.0x5,0x0c3788
0c3704  movb RL1,0xe336
0c3708  jb r1.0x4,0x0c3788
0c370c  jnb 0xfdb6.0x0,0x0c3788
0c3710  movb RL2,0xcb55
0c3714  cmpb RL2,0x383
0c3718  jmpa cc_ULE,0x0c3788
0c371c  jb 0xfda4.0x2,0x0c3788
0c3720  jb 0xfd9e.0x4,0x0c3788
0c3724  jb 0xfd9e.0x5,0x0c3788
0c3728  jb 0xfd7e.0x5,0x0c3788
0c372c  jb 0xfdaa.0xe,0x0c3788
0c3730  jnb 0xfdb6.0x4,0x0c375a
0c3734  jnb 0xfdb6.0xf,0x0c375a
0c3738  jnb 0xfdb6.0x2,0x0c3746
0c373c  mov r13,[r12+#0x6a]
0c3740  cmp r13,0x882
0c3744  jmpr cc_C,0x0c3758
0c3746  LAB_0c3746: jnb 0xfdb6.0x3,0x0c375a
0c374a  mov r13,[r12+#0x6a]
0c374e  cmp r13,0x884
0c3752  jmpr cc_ULE,0x0c375a
0c3754  movb RL6,#0x2
0c3756  jmpr cc_UC,0x0c375a
0c3758  LAB_0c3758: movb RL6,#0x1
0c375a  LAB_0c375a: cmpb RL6,#0x0
0c375c  jmpr cc_NE,0x0c3762
0c375e  calls 0x0c93c6
0c3762  LAB_0c3762: jb 0xfd7e.0x5,0x0c3788
0c3766  jnb 0xfd5e.0xf,0x0c3774
0c376a  cmpb RL6,#0x0
0c376c  jmpr cc_EQ,0x0c3774
0c376e  mov r12,0xd6b6
0c3772  jmpr cc_NE,0x0c3786
0c3774  LAB_0c3774: mov r12,#0x74
0c3778  movbz r13,RL6
0c377a  calls 0x0b6f98
0c377e  bmov 0xfdac.0x4,0xfd9c.0x1
0c3782  bclr 0xfd52.0x7
0c3784  jmpr cc_UC,0x0c3788
0c3786  LAB_0c3786: bset 0xfd52.0x7
0c3788  LAB_0c3788: mov r6,[r0+]
0c378a  rets
*/
