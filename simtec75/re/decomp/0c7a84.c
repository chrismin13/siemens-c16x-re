// thr_diag_pos_10ms @ 0c7a84  (244 bytes)

/* 10 ms (task 0x43 via 0d5410): monitors throttle tracking error |setpoint-angle| > 0x707D4 and
   ctrl effort |0xD0A0| > 0x70666 (fault 0x3F P2101), and limp spring return |angle-0xD0C0| >
   0x707D2 (fault 0x41 P2119) */

void thr_diag_pos_10ms(void)

{
  bool bVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar3 = 0;
  bVar1 = false;
  if ((v_tps_start_flags & 0x10) != 0) {
    obd_fault_heal(0x3f);
    DAT_00fda4 = DAT_00fda4 & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
    obd_fault_heal(0x41);
    goto LAB_0c7b6e;
  }
  if ((v_mon_faults_c & 0x40) == 0) {
    if (((v_eng_flags & 1) == 0) && ((DAT_00fda4 & 0x8000) != 0)) {
      return;
    }
    uVar2 = lib_absdiff_u16(v_thr_setpoint,v_thr_angle);
    if (c_thr_pos_err_max < uVar2) {
      if (v_thr_pos_err_deb == '\0') {
        uVar3 = 4;
        goto LAB_0c7ad0;
      }
      v_thr_pos_err_deb = v_thr_pos_err_deb + -1;
    }
    else {
      v_thr_pos_err_deb = c_thr_deb_pos_err;
LAB_0c7ad0:
      bVar1 = true;
    }
    uVar2 = lib_abs_s16_rt(DAT_00d0a0);
    if (c_thr_ctrl_effort_max < uVar2) {
      if (v_thr_ctrl_err_deb != '\0') {
        v_thr_ctrl_err_deb = v_thr_ctrl_err_deb + -1;
        goto LAB_0c7afc;
      }
      uVar3 = 1;
    }
    else {
      v_thr_ctrl_err_deb = c_thr_deb_ctrl_effort;
    }
    bVar1 = true;
LAB_0c7afc:
    if (!bVar1) {
      return;
    }
    obd_fault_report(0x3f,uVar3);
    DAT_00fda4 = DAT_00fda4 & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
    return;
  }
  if ((v_tps_start_flags & 0x100) != 0) {
    return;
  }
  if (((v_eng_flags & 1) == 0) && ((DAT_00fda6 & 2) != 0)) {
    return;
  }
  uVar2 = lib_absdiff_u16(v_thr_angle,v_thr_rest_angle);
  if (c_thr_limp_err_max < uVar2) {
    if (v_thr_limp_err_deb == '\0') {
      uVar3 = 1;
      goto LAB_0c7b48;
    }
    v_thr_limp_err_deb = v_thr_limp_err_deb + -1;
  }
  else {
    v_thr_limp_err_deb = c_thr_deb_spring;
LAB_0c7b48:
    bVar1 = true;
  }
  if (!bVar1) {
    return;
  }
  obd_fault_report(0x41,uVar3);
LAB_0c7b6e:
  DAT_00fda6 = DAT_00fda6 & 0xfffd | v_flt_status_tmp & 2;
  return;
}


/* ---- disassembly ----
0c7a84  mov [-r0],r8
0c7a86  mov [-r0],r6
0c7a88  movb RL6,#0x0
0c7a8a  mov r8,#0x0
0c7a8c  jnb 0xfd6a.0x4,0x0c7a94
0c7a90  jmpa cc_UC,0x0c7b5a
0c7a94  LAB_0c7a94: jb 0xfd28.0x6,0x0c7b12
0c7a98  jb 0xfdbe.0x0,0x0c7aa4
0c7a9c  jnb 0xfda4.0xf,0x0c7aa4
0c7aa0  jmpa cc_UC,0x0c7b72
0c7aa4  LAB_0c7aa4: mov r12,0xd0be
0c7aa8  mov r13,0xd0bc
0c7aac  calls 0x0a4ea8
0c7ab0  cmp r4,0x7d4
0c7ab4  jmpr cc_ULE,0x0c7ac8
0c7ab6  movb RL1,0xcad7
0c7aba  cmpb RL1,#0x0
0c7abc  jmpr cc_ULE,0x0c7ac4
0c7abe  addb 0xcad7,0xff1e
0c7ac2  jmpr cc_UC,0x0c7ad2
0c7ac4  LAB_0c7ac4: movb RL6,#0x4
0c7ac6  jmpr cc_UC,0x0c7ad0
0c7ac8  LAB_0c7ac8: movb RL1,0x346
0c7acc  movb 0xcad7,RL1
0c7ad0  LAB_0c7ad0: mov r8,#0x1
0c7ad2  LAB_0c7ad2: mov r12,0xd0a0
0c7ad6  calls 0x0dfe46
0c7ada  cmp r4,0x666
0c7ade  jmpr cc_ULE,0x0c7af2
0c7ae0  movb RL1,0xcad9
0c7ae4  cmpb RL1,#0x0
0c7ae6  jmpr cc_ULE,0x0c7aee
0c7ae8  addb 0xcad9,0xff1e
0c7aec  jmpr cc_UC,0x0c7afc
0c7aee  LAB_0c7aee: movb RL6,#0x1
0c7af0  jmpr cc_UC,0x0c7afa
0c7af2  LAB_0c7af2: movb RL1,0x333
0c7af6  movb 0xcad9,RL1
0c7afa  LAB_0c7afa: mov r8,#0x1
0c7afc  LAB_0c7afc: cmp r8,#0x0
0c7afe  jmpa cc_EQ,0x0c7b72
0c7b02  mov r12,#0x3f
0c7b06  movbz r13,RL6
0c7b08  calls 0x0b6f98
0c7b0c  bmov 0xfda4.0xf,0xfd9c.0x1
0c7b10  jmpr cc_UC,0x0c7b72
0c7b12  LAB_0c7b12: jb 0xfd6a.0x8,0x0c7b72
0c7b16  jb 0xfdbe.0x0,0x0c7b1e
0c7b1a  jb 0xfda6.0x1,0x0c7b72
0c7b1e  LAB_0c7b1e: mov r12,0xd0bc
0c7b22  mov r13,0xd0c0
0c7b26  calls 0x0a4ea8
0c7b2a  cmp r4,0x7d2
0c7b2e  jmpr cc_ULE,0x0c7b40
0c7b30  movb RL1,0xcad8
0c7b34  jmpr cc_NE,0x0c7b3a
0c7b36  movb RL6,#0x1
0c7b38  jmpr cc_UC,0x0c7b48
0c7b3a  LAB_0c7b3a: addb 0xcad8,0xff1e
0c7b3e  jmpr cc_UC,0x0c7b4a
0c7b40  LAB_0c7b40: movb RL1,0x348
0c7b44  movb 0xcad8,RL1
0c7b48  LAB_0c7b48: mov r8,#0x1
0c7b4a  LAB_0c7b4a: cmp r8,#0x0
0c7b4c  jmpr cc_EQ,0x0c7b72
0c7b4e  mov r12,#0x41
0c7b52  movbz r13,RL6
0c7b54  calls 0x0b6f98
0c7b58  jmpr cc_UC,0x0c7b6e
0c7b5a  LAB_0c7b5a: mov r12,#0x3f
0c7b5e  calls 0x0b7548
0c7b62  bmov 0xfda4.0xf,0xfd9c.0x1
0c7b66  mov r12,#0x41
0c7b6a  calls 0x0b7548
0c7b6e  LAB_0c7b6e: bmov 0xfda6.0x1,0xfd9c.0x1
0c7b72  LAB_0c7b72: mov r6,[r0+]
0c7b74  mov r8,[r0+]
0c7b76  rets
*/
