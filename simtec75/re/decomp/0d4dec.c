// sens_cadb_filter @ 0d4dec  (56 bytes)

/* segment task part (from 0d5cb0): runs the rpm calculation 0c7c20, then splits rpm gradient CADB
   into slow CBD1 (filter 7025E) and fast CBD0; nothing reads those two */

void sens_cadb_filter(void)

{
  crk_rpm_seg_calc();
  if (c_rpm_grad_split_filt == '\0') {
    DAT_00cbd1 = '\0';
  }
  else {
    DAT_00cbd1 = lib_lerp_s16((short)DAT_00cbd1,(short)v_rpm_grad,c_rpm_grad_split_filt);
  }
  DAT_00cbd0 = lib_add_sat_s8((short)v_rpm_grad,(short)-DAT_00cbd1);
  return;
}


/* ---- disassembly ----
0d4dec  calls 0x0c7c20
0d4df0  movb RL1,0x25e
0d4df4  jmpr cc_EQ,0x0d4e0a
0d4df6  movbs r12,0xcbd1
0d4dfa  movbs r13,0xcadb
0d4dfe  movbz r14,RL1
0d4e00  calls 0x0a4352
0d4e04  movb 0xcbd1,RL4
0d4e08  jmpr cc_UC,0x0d4e0e
0d4e0a  LAB_0d4e0a: movb 0xcbd1,0xff1c
0d4e0e  LAB_0d4e0e: movbs r12,0xcadb
0d4e12  movb RL1,0xcbd1
0d4e16  negb RL1
0d4e18  movbs r13,RL1
0d4e1a  calls 0x0a4232
0d4e1e  movb 0xcbd0,RL4
0d4e22  rets
*/
