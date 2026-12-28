// obd_oil_pressure_diag @ 0dba2c  (200 bytes)

/* 10 ms soft timer 24: P0520 (0x19) oil pressure switch vs rpm32>0x70296 (63) and delays
   0x7074A/0x70734 */

void obd_oil_pressure_diag(ushort param_1)

{
  bool bVar1;
  bool bVar2;
  
  if (((v_eng_flags2 & 0x40) == 0) ||
     (param_1 = (ushort)c_oil_sw_start_dly, param_1 < v_stop_time_s)) {
    param_1 = param_1 | 0x4000;
  }
  bVar1 = false;
  if ((v_lam_oil_flags & 0x4000) == 0) {
    DAT_00e756 = c_oil_sw_stop_dly;
  }
  else if (DAT_00e756 == 0) {
    bVar1 = true;
  }
  else {
    DAT_00e756 = DAT_00e756 + -1;
  }
  bVar2 = false;
  if (c_oil_sw_rpm32_min < v_rpm32) {
    if (DAT_00e754 == 0) {
      bVar2 = true;
    }
    else {
      DAT_00e754 = DAT_00e754 + -1;
    }
  }
  else {
    DAT_00e754 = c_oil_sw_rpm_dly;
  }
  if ((v_pwr_flags & 0x800) == 0) {
    DAT_00f620 = 0;
    return;
  }
  if (((v_crk_flags & 0x40) == 0) && ((v_crk_flags & 0x200) == 0)) {
    if ((param_1 & 0x4000) == 0) {
      DAT_00f620 = 1;
      return;
    }
    if ((v_drv_flags & 0x400) == 0) {
      obd_fault_report_deb(0x19,1);
    }
    else {
      obd_fault_report(0x19,0);
    }
  }
  else {
    if ((DAT_00fd74 & 0x2000) == 0) {
      DAT_00f620 = 0;
      return;
    }
    if ((DAT_00fda0 & 0x200) != 0) {
      DAT_00f620 = 0;
      return;
    }
    if ((v_eng_flags & 1) != 0) {
      DAT_00f620 = 1;
      return;
    }
    if ((v_eng_flags & 2) != 0) {
      DAT_00f620 = 1;
      return;
    }
    if (!bVar1) {
      DAT_00f620 = 1;
      return;
    }
    if (!bVar2) {
      DAT_00f620 = 1;
      return;
    }
    if ((v_drv_flags & 0x400) == 0) {
      obd_fault_report(0x19,0);
      DAT_00f620 = 0;
      DAT_00fda0 = DAT_00fda0 & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
      return;
    }
    obd_fault_report_deb(0x19,2);
  }
  DAT_00fda0 = DAT_00fda0 & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
  DAT_00f620 = 1;
  return;
}


/* ---- disassembly ----
0dba2c  jnb 0xfdc2.0x6,0x0dba3e
0dba30  movbz r12,0x2f3
0dba34  cmp r12,0xe736
0dba38  jmpr cc_C,0x0dba3e
0dba3a  bclr r12.0xe
0dba3c  jmpr cc_UC,0x0dba40
0dba3e  LAB_0dba3e: bset r12.0xe
0dba40  LAB_0dba40: bclr r12.0xf
0dba42  jnb 0xfd52.0xe,0x0dba56
0dba46  mov r13,0xe756
0dba4a  jmpr cc_EQ,0x0dba52
0dba4c  add 0xe756,0xff1e
0dba50  jmpr cc_UC,0x0dba5e
0dba52  LAB_0dba52: bset r12.0xf
0dba54  jmpr cc_UC,0x0dba5e
0dba56  LAB_0dba56: mov r13,0x734
0dba5a  mov 0xe756,r13
0dba5e  LAB_0dba5e: bclr r12.0xd
0dba60  movb RL1,0xcada
0dba64  cmpb RL1,0x296
0dba68  jmpr cc_ULE,0x0dba7a
0dba6a  mov r13,0xe754
0dba6e  jmpr cc_EQ,0x0dba76
0dba70  add 0xe754,0xff1e
0dba74  jmpr cc_UC,0x0dba82
0dba76  LAB_0dba76: bset r12.0xd
0dba78  jmpr cc_UC,0x0dba82
0dba7a  LAB_0dba7a: mov r13,0x74a
0dba7e  mov 0xe754,r13
0dba82  LAB_0dba82: jnb 0xfd8a.0xb,0x0dbaee
0dba86  jb 0xfd8c.0x6,0x0dbaae
0dba8a  jb 0xfd8c.0x9,0x0dbaae
0dba8e  jnb r12.0xe,0x0dbad8
0dba92  jb 0xfd40.0xa,0x0dbaa2
0dba96  mov r12,#0x19
0dba9a  mov r13,#0x1
0dba9c  calls 0x0b6b68
0dbaa0  jmpr cc_UC,0x0dbad4
0dbaa2  LAB_0dbaa2: mov r12,#0x19
0dbaa6  mov r13,#0x0
0dbaa8  calls 0x0b6f98
0dbaac  jmpr cc_UC,0x0dbad4
0dbaae  LAB_0dbaae: jnb 0xfd74.0xd,0x0dbaee
0dbab2  jb 0xfda0.0x9,0x0dbaee
0dbab6  jb 0xfdbe.0x0,0x0dbad8
0dbaba  jb 0xfdbe.0x1,0x0dbad8
0dbabe  jnb r12.0xf,0x0dbad8
0dbac2  jnb r12.0xd,0x0dbad8
0dbac6  jnb 0xfd40.0xa,0x0dbae0
0dbaca  mov r12,#0x19
0dbace  mov r13,#0x2
0dbad0  calls 0x0b6b68
0dbad4  LAB_0dbad4: bmov 0xfda0.0x9,0xfd9c.0x1
0dbad8  LAB_0dbad8: mov r12,#0x1
0dbada  mov 0xf620,r12
0dbade  rets
0dbae0  LAB_0dbae0: mov r12,#0x19
0dbae4  mov r13,#0x0
0dbae6  calls 0x0b6f98
0dbaea  bmov 0xfda0.0x9,0xfd9c.0x1
0dbaee  LAB_0dbaee: mov 0xf620,0xff1c
0dbaf2  rets
*/
