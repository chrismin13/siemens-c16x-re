// misf_seg_task @ 0cab9e  (144 bytes)

/* segment misfire coordinator: buffers rpm/load, calls inhibit/roughness/cat-weight/eval and slot-0
   wheel adapt */

void misf_seg_task(void)

{
  ushort uVar1;
  ushort uVar2;
  
  if (v_misf_start_skip != '\0') {
    v_misf_start_skip = v_misf_start_skip + -1;
  }
  v_misf_cyl_idx = v_seg_cyl_prev;
  v_misf_cyl_bit = (byte)(1 << (ushort)v_seg_cyl_prev);
  uVar1 = (ushort)v_seg_cyl_prev * 2 + 0xe3e8;
  v_misf_rpm_seg = *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000);
  uVar2 = (ushort)v_seg_cyl_prev * 2 + 0xe3f0;
  v_misf_load_seg = *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000);
  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = v_rpm;
  *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = v_air_charge_pred;
  misf_inhibit_check();
  misf_roughness_calc();
  misf_cat_damage_weight();
  misf_eval_cycle();
  if (v_misf_cyl_idx == 0) {
    misf_crk_adapt_chk();
    misf_wheel_adapt_enable();
    misf_wheel_adapt_update();
    misf_crk_adapt_diag();
  }
  (&DAT_00e3bc)[v_misf_cyl_idx] = v_tooth_period_x120;
  if ((v_misf_cyl_bit & v_inj_evt_flags) != 0) {
    v_misf_cyl_injected = v_misf_cyl_injected | v_misf_cyl_bit;
    return;
  }
  v_misf_cyl_injected = v_misf_cyl_injected & ~v_misf_cyl_bit;
  return;
}


/* ---- disassembly ----
0cab9e  movb RL1,0xcb03
0caba2  jmpr cc_EQ,0x0caba8
0caba4  addb 0xcb03,0xff1e
0caba8  LAB_0caba8: movb RL1,0xcadf
0cabac  movb 0xcb0c,RL1
0cabb0  movbz r12,RL1
0cabb2  mov r2,#0x1
0cabb4  shl r2,r12
0cabb6  movb 0xcb0d,RL2
0cabba  mov r12,#0xe3e8
0cabbe  movbz r13,RL1
0cabc0  shl r13,#0x1
0cabc2  add r12,r13
0cabc4  mov 0xe39e,[r12]
0cabc8  mov r14,#0xe3f0
0cabcc  add r14,r13
0cabce  mov 0xe3a0,[r14]
0cabd2  mov [r12],0xe15a
0cabd6  mov [r14],0xd6de
0cabda  calla cc_UC,0x0caebe
0cabde  calla cc_UC,0x0cb126
0cabe2  calla cc_UC,0x0cb346
0cabe6  calls 0x0c6b3a
0cabea  movb RL1,0xcb0c
0cabee  jmpr cc_NE,0x0cac00
0cabf0  calls 0x0c713a
0cabf4  calla cc_UC,0x0cad46
0cabf8  calla cc_UC,0x0cadf4
0cabfc  calls 0x0c7154
0cac00  LAB_0cac00: mov r12,0xf744
0cac04  movbz r13,0xcb0c
0cac08  shl r13,#0x1
0cac0a  mov [r13+#0xe3bc],r12
0cac0e  movbz r12,0xcb0d
0cac12  and r12,0xfdde
0cac16  jmpr cc_EQ,0x0cac22
0cac18  movb RL1,0xcb0d
0cac1c  orb 0xcb0a,RL1
0cac20  rets
0cac22  LAB_0cac22: movb RL1,0xcb0d
0cac26  cplb RL1
0cac28  andb 0xcb0a,RL1
0cac2c  rets
*/
