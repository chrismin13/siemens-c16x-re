// misf_eval_reset @ 09bf82  (134 bytes)

/* Boot/clear init (0dd90c, 0b1332): zeroes all 200-rev & 1000-rev misfire counters, per-cyl arrays
   0xC898/0xC8A0, fuel-cut mask 0xE007, and flags 0xFD0E.14/.15, 0xFD10.0..10 */

void misf_eval_reset(void)

{
  ushort uVar1;
  byte bVar2;
  
  v_misf_cat_cyl_mask = 0;
  v_misf_em1_cyl_mask = 0;
  v_misf_em2_cyl_mask = 0;
  v_misf_cut_cyl_mask = 0;
  DAT_00e00d = 0;
  DAT_00e00c = 0;
  v_misf_cat_seg_cnt = 0;
  v_misf_em_seg_cnt = 0;
  v_misf_cat_tot_cnt = 0;
  v_misf_em_tot_cnt = 0;
  DAT_00c894 = 0;
  DAT_00e006 = 0;
  DAT_00e009 = 0;
  DAT_00e00a = 0;
  DAT_00e00b = 0;
  DAT_00c8a8 = 0;
  DAT_00c8aa = 0;
  DAT_00c8ac = 0;
  DAT_00c8ae = 0;
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xffef;
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xffbf;
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xfeff;
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xffdf;
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xff7f;
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xfdff;
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xfbff;
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xfffe;
  uVar1 = v_thr_misf_flags;
  v_thr_misf_flags = uVar1 & 0x7fff;
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xfffd;
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xfffb;
  uVar1 = v_thr_misf_flags;
  v_thr_misf_flags = uVar1 & 0xbfff;
  uVar1 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar1 & 0xfff7;
  bVar2 = 0;
  do {
    (&v_misf_cat_cyl_cnt)[bVar2] = 0;
    (&v_misf_em_cyl_cnt)[bVar2] = 0;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 4);
  DAT_00e008 = 0;
  return;
}


/* ---- disassembly ----
09bf82  mov [-r0],r6
09bf84  mov 0xc886,0xff1c
09bf88  mov 0xc888,0xff1c
09bf8c  mov 0xc88a,0xff1c
09bf90  movb 0xe007,0xff1c
09bf94  movb 0xe00d,0xff1c
09bf98  movb 0xe00c,0xff1c
09bf9c  mov 0xc890,0xff1c
09bfa0  mov 0xc892,0xff1c
09bfa4  mov 0xc88c,0xff1c
09bfa8  mov 0xc88e,0xff1c
09bfac  mov 0xc894,0xff1c
09bfb0  movb 0xe006,0xff1c
09bfb4  movb 0xe009,0xff1c
09bfb8  movb 0xe00a,0xff1c
09bfbc  movb 0xe00b,0xff1c
09bfc0  mov 0xc8a8,0xff1c
09bfc4  mov 0xc8aa,0xff1c
09bfc8  mov 0xc8ac,0xff1c
09bfcc  mov 0xc8ae,0xff1c
09bfd0  bclr 0xfd10.0x4
09bfd2  bclr 0xfd10.0x6
09bfd4  bclr 0xfd10.0x8
09bfd6  bclr 0xfd10.0x5
09bfd8  bclr 0xfd10.0x7
09bfda  bclr 0xfd10.0x9
09bfdc  bclr 0xfd10.0xa
09bfde  bclr 0xfd10.0x0
09bfe0  bclr 0xfd0e.0xf
09bfe2  bclr 0xfd10.0x1
09bfe4  bclr 0xfd10.0x2
09bfe6  bclr 0xfd0e.0xe
09bfe8  bclr 0xfd10.0x3
09bfea  movb RL6,#0x0
09bfec  LAB_09bfec: mov r4,#0x0
09bfee  movbz r12,RL6
09bff0  shl r12,#0x1
09bff2  mov [r12+#0xc898],r4
09bff6  mov [r12+#0xc8a0],r4
09bffa  addb RL6,#0x1
09bffc  cmpb RL6,#0x4
09bffe  jmpr cc_C,0x09bfec
09c000  movb 0xe008,0xff1c
09c004  mov r6,[r0+]
09c006  rets
*/
