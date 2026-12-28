// lam_ctrl_enable @ 0da456  (174 bytes)

/* task 0x25 (10 ms): post-FC delay +0x26 (0x705E8 = 1 -> 10 ms) -> 0xFDB6.10; calls
   lam_fullload_open_loop (0da620); sets 0xFD80.8 when !0xFD44.4 AND (0xCC0C==0 override OR all CL
   gates hold: post-FC, O2 ready, rpm>0x701E9, !crank, !0xFDC2.8/.10/.14, !0xFD7A.11, !0xFD4C.1,
   !0xFD6C.12, warm ready, !0xFD80.9); 0xFDB6.0 = 0xFD80.8 && !0xFDBA.1; copies 0xF46A -> 0xE74C */

void lam_ctrl_enable(short param_1)

{
  ushort uVar1;
  short sVar2;
  
  sVar2 = v_lam_obj_ptr;
  if ((v_eng_flags & 0x20) == 0) {
    uVar1 = v_lam_obj_ptr + 0x26;
    if (*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) == 0) {
      v_lam_cl_flags = v_lam_cl_flags | 0x400;
      param_1 = 0;
    }
    else {
      param_1 = *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + -1;
      *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) = param_1;
    }
  }
  else {
    *(undefined2 *)((uint3)(v_lam_obj_ptr + 0x26U & 0x3fff) + 0x70000) = c_lam_fc_cl_dly;
    v_lam_cl_flags = v_lam_cl_flags & 0xfbff;
  }
  lam_fullload_open_loop(param_1);
  if (((v_obd_mon_inhibit & 0x10) == 0) &&
     ((v_lam_hold_cnt == '\0' ||
      (((((((((v_lam_cl_flags & 0x400) != 0 &&
             ((*(ushort *)((uint3)(sVar2 + 0x68U & 0x3fff) + 0x70000) & 1) != 0 ||
              (v_eng_flags3 & 0x80) != 0)) && (c_lam_cl_rpm_min < v_rpm32)) &&
           (((v_eng_flags & 2) == 0 && ((v_eng_flags2 & 0x100) == 0)))) &&
          (((v_eng_flags2 & 0x4000) == 0 &&
           (((DAT_00fd7a & 0x800) == 0 && ((v_eng_flags2 & 0x400) == 0)))))) &&
         ((v_cyl_cut_flags & 2) == 0)) &&
        (((v_tq_ctrl_flags & 0x1000) == 0 &&
         ((((v_eng_flags & 4) != 0 && ((v_lam_oil_flags & 1) != 0)) ||
          (((v_eng_flags & 4) == 0 && ((v_cam_flags & 0x8000) != 0)))))))) &&
       ((v_eng_fc_flags & 0x200) == 0)))))) {
    v_eng_fc_flags = v_eng_fc_flags | 0x100;
  }
  else {
    v_eng_fc_flags = v_eng_fc_flags & 0xfeff;
  }
  if (((v_eng_fc_flags & 0x100) == 0) || ((v_cat_purge_flags & 2) != 0)) {
    v_lam_cl_flags = v_lam_cl_flags & 0xfffe;
    v_mon_flags_1 = v_mon_flags_1 & 0xff7f;
  }
  else {
    v_lam_cl_flags = v_lam_cl_flags | 1;
    v_eng_fc_flags = v_eng_fc_flags | 0x80;
    v_start_gear_flags = v_start_gear_flags & 0xefff;
  }
  v_lam_stft_filt_copy = v_lam_stft_filt;
  return;
}


/* ---- disassembly ----
0da456  mov r12,0xf5ec
0da45a  jnb 0xfdbe.0x5,0x0da46a
0da45e  mov r13,0x5e8
0da462  mov [r12+#0x26],r13
0da466  bclr 0xfdb6.0xa
0da468  jmpr cc_UC,0x0da47e
0da46a  LAB_0da46a: mov r13,r12
0da46c  add r13,#0x26
0da470  mov r14,[r13]
0da472  jmpr cc_EQ,0x0da47c
0da474  mov r14,[r13]
0da476  sub r14,#0x1
0da478  mov [r13],r14
0da47a  jmpr cc_UC,0x0da47e
0da47c  LAB_0da47c: bset 0xfdb6.0xa
0da47e  LAB_0da47e: mov [-r0],r12
0da480  calls 0x0da620
0da484  mov r12,[r0+]
0da486  jb 0xfd44.0x4,0x0da4e4
0da48a  movb RL1,0xcc0c
0da48e  jmpa cc_EQ,0x0da4e0
0da492  jnb 0xfdb6.0xa,0x0da4e4
0da496  mov r13,[r12+#0x68]
0da49a  and r13,#0x1
0da49c  mov r12,#0x0
0da49e  bmov r12.0x0,0xfd7e.0x7
0da4a2  or r13,r12
0da4a4  jmpr cc_EQ,0x0da4e4
0da4a6  movb RL2,0xcada
0da4aa  cmpb RL2,0x1e9
0da4ae  jmpr cc_ULE,0x0da4e4
0da4b0  jb 0xfdbe.0x1,0x0da4e4
0da4b4  jb 0xfdc2.0x8,0x0da4e4
0da4b8  jb 0xfdc2.0xe,0x0da4e4
0da4bc  jb 0xfd7a.0xb,0x0da4e4
0da4c0  jb 0xfdc2.0xa,0x0da4e4
0da4c4  jb 0xfd4c.0x1,0x0da4e4
0da4c8  jb 0xfd6c.0xc,0x0da4e4
0da4cc  jnb 0xfdbe.0x2,0x0da4d4
0da4d0  jb 0xfd52.0x0,0x0da4dc
0da4d4  LAB_0da4d4: jb 0xfdbe.0x2,0x0da4e4
0da4d8  jnb 0xfd50.0xf,0x0da4e4
0da4dc  LAB_0da4dc: jb 0xfd80.0x9,0x0da4e4
0da4e0  LAB_0da4e0: bset 0xfd80.0x8
0da4e2  jmpr cc_UC,0x0da4e6
0da4e4  LAB_0da4e4: bclr 0xfd80.0x8
0da4e6  LAB_0da4e6: jnb 0xfd80.0x8,0x0da4f6
0da4ea  jb 0xfdba.0x1,0x0da4f6
0da4ee  bset 0xfdb6.0x0
0da4f0  bset 0xfd80.0x7
0da4f2  bclr 0xfdc4.0xc
0da4f4  jmpr cc_UC,0x0da4fa
0da4f6  LAB_0da4f6: bclr 0xfdb6.0x0
0da4f8  bclr 0xfd62.0x7
0da4fa  LAB_0da4fa: mov r12,0xf46a
0da4fe  mov 0xe74c,r12
0da502  rets
*/
