// evap_steady_detect @ 0aca7c  (196 bytes)

/* steady rpm/load detector for canister-load probe -> 0xFD28.5 */

void evap_steady_detect(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  if ((v_obd_dc_flags & 1) == 0) {
    DAT_00d098 = v_rpm;
    DAT_00d09a = v_air_charge_pred;
  }
  else {
    DAT_00d098 = lib_lerp_u16(DAT_00d098,v_rpm,c_evap_steady_rpm_pt1);
    uVar1 = lib_absdiff_u16(v_rpm,DAT_00d098);
    if (uVar1 < c_evap_steady_rpm_diff) {
      v_mon_faults_c = v_mon_faults_c | 0x20;
    }
    else {
      DAT_00d098 = v_rpm;
      v_mon_faults_c = v_mon_faults_c & 0xffdf;
    }
    DAT_00d09a = lib_lerp_u16(DAT_00d09a,v_air_charge_pred,c_evap_steady_load_pt1);
    uVar1 = lib_absdiff_u16(v_air_charge_pred,DAT_00d09a);
    if (c_evap_steady_load_diff <= uVar1) {
      DAT_00d09a = v_air_charge_pred;
      v_mon_faults_c = v_mon_faults_c & 0xffdf;
    }
    if ((v_mon_faults_c & 0x20) == 0) {
      DAT_00d09c = 0;
      DAT_00c1e5 = 0;
      return;
    }
    if ((DAT_00d09c <= c_evap_steady_air_sum) && (DAT_00c1e5 <= c_evap_steady_cnt_max)) {
      uVar2 = lib_mul_u16_shr16(v_air_flow_ref,0x800);
      DAT_00d09c = lib_add_sat_u16(DAT_00d09c,uVar2);
      if (DAT_00c1e5 != 0xff) {
        DAT_00c1e5 = DAT_00c1e5 + 1;
      }
      v_mon_faults_c = v_mon_faults_c & 0xffdf;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0aca7c  jnb 0xfd60.0x0,0x0acb2e
0aca80  mov r12,0xd098
0aca84  mov r13,0xe15a
0aca88  mov r14,0x66c
0aca8c  calls 0x0a438a
0aca90  mov 0xd098,r4
0aca94  mov r12,0xe15a
0aca98  mov r13,r4
0aca9a  calls 0x0a4ea8
0aca9e  cmp r4,0x678
0acaa2  jmpr cc_NC,0x0acaa8
0acaa4  bset 0xfd28.0x5
0acaa6  jmpr cc_UC,0x0acab2
0acaa8  LAB_0acaa8: mov r12,0xe15a
0acaac  mov 0xd098,r12
0acab0  bclr 0xfd28.0x5
0acab2  LAB_0acab2: mov r12,0xd09a
0acab6  mov r13,0xd6de
0acaba  mov r14,0x5fe
0acabe  calls 0x0a438a
0acac2  mov 0xd09a,r4
0acac6  mov r12,0xd6de
0acaca  mov r13,r4
0acacc  calls 0x0a4ea8
0acad0  cmp r4,0x606
0acad4  jmpr cc_C,0x0acae0
0acad6  mov r12,0xd6de
0acada  mov 0xd09a,r12
0acade  bclr 0xfd28.0x5
0acae0  LAB_0acae0: jnb 0xfd28.0x5,0x0acb24
0acae4  mov r12,0xd09c
0acae8  cmp r12,0x614
0acaec  jmpr cc_UGT,0x0acb3e
0acaee  movb RL1,0xc1e5
0acaf2  cmpb RL1,0x2f1
0acaf6  jmpr cc_UGT,0x0acb3e
0acaf8  mov r12,0xd6e4
0acafc  mov r13,#0x800
0acb00  calls 0x0a4b74
0acb04  mov r13,r4
0acb06  mov r12,0xd09c
0acb0a  calls 0x0a42e6
0acb0e  mov 0xd09c,r4
0acb12  movb RL1,0xc1e5
0acb16  cmpb RL1,#0xff
0acb1a  jmpr cc_NC,0x0acb20
0acb1c  subb 0xc1e5,0xff1e
0acb20  LAB_0acb20: bclr 0xfd28.0x5
0acb22  rets
0acb24  LAB_0acb24: mov 0xd09c,0xff1c
0acb28  movb 0xc1e5,0xff1c
0acb2c  rets
0acb2e  LAB_0acb2e: mov r12,0xe15a
0acb32  mov 0xd098,r12
0acb36  mov r13,0xd6de
0acb3a  mov 0xd09a,r13
0acb3e  LAB_0acb3e: rets
*/
