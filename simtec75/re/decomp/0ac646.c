// evap_valve_pwm @ 0ac646  (164 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* purge valve duty 0xD070 clamp 0x70098..0x7009A -> PWM 0xF720; $AE override 0xC7BA; P0443 fault
   duty 0x700C6 */

void evap_valve_pwm(void)

{
  ushort uVar1;
  
  if ((v_evap_flags & 0x80) == 0) {
    evap_flow_clear();
    uVar1 = ram0x070098;
  }
  else {
    if (((v_obd_dc_flags & 0x1000) == 0) && (v_evap_purge_ratio != 0)) {
      evap_valve_model();
      evap_flow_transport_model();
    }
    else {
      evap_flow_clear();
      if ((v_obd_dc_flags & 0x1000) != 0) {
        DAT_00d06e = DAT_00e356 >> 1;
      }
    }
    uVar1 = lib_add_u16_s16_sat_u16(DAT_00d06e,ram0x070096 >> 1);
  }
  if ((v_drv_misc_flags & 0x4000) == 0) {
    v_evap_valve_duty = c_evap_duty_diag_min;
    if ((DAT_00fda4 & 4) == 0) {
      v_evap_valve_duty = uVar1;
    }
  }
  else {
    v_evap_valve_duty = (ushort)v_purge_devctl_duty << 7;
  }
  if (ram0x07009a < v_evap_valve_duty) {
    v_evap_valve_duty = ram0x07009a;
  }
  else if (v_evap_valve_duty < ram0x070098) {
    v_evap_valve_duty = ram0x070098;
  }
  DAT_00f720 = (short)((uint)DAT_00f71e * (uint)(v_evap_valve_duty << 1) >> 0x10);
  if (DAT_00d06e == 0) {
    v_mon_faults_c = v_mon_faults_c & 0xfff7;
    return;
  }
  v_mon_faults_c = v_mon_faults_c | 8;
  return;
}


/* ---- disassembly ----
0ac646  jnb 0xfd26.0x7,0x0ac684
0ac64a  jb 0xfd60.0xc,0x0ac660
0ac64e  mov r12,0xd026
0ac652  cmp r12,#0x0
0ac654  jmpr cc_ULE,0x0ac660
0ac656  calls 0x0ac728
0ac65a  calls 0x0ac880
0ac65e  jmpr cc_UC,0x0ac672
0ac660  LAB_0ac660: calls 0x0ac6ea
0ac664  jnb 0xfd60.0xc,0x0ac672
0ac668  mov r12,0xe356
0ac66c  shr r12,#0x1
0ac66e  mov 0xd06e,r12
0ac672  LAB_0ac672: mov r12,0xd06e
0ac676  mov r13,0x96
0ac67a  ashr r13,#0x1
0ac67c  calls 0x0a42f4
0ac680  mov r12,r4
0ac682  jmpr cc_UC,0x0ac68c
0ac684  LAB_0ac684: calls 0x0ac6ea
0ac688  mov r12,0x98
0ac68c  LAB_0ac68c: jnb 0xfd3a.0xe,0x0ac698
0ac690  movbz r12,0xc7ba
0ac694  shl r12,#0x7
0ac696  jmpr cc_UC,0x0ac6a0
0ac698  LAB_0ac698: jnb 0xfda4.0x2,0x0ac6a0
0ac69c  mov r12,0xc6
0ac6a0  LAB_0ac6a0: cmp r12,0x9a
0ac6a4  jmpr cc_ULE,0x0ac6b0
0ac6a6  mov r12,0x9a
0ac6aa  mov 0xd070,r12
0ac6ae  jmpr cc_UC,0x0ac6c4
0ac6b0  LAB_0ac6b0: cmp r12,0x98
0ac6b4  jmpr cc_NC,0x0ac6c0
0ac6b6  mov r12,0x98
0ac6ba  mov 0xd070,r12
0ac6be  jmpr cc_UC,0x0ac6c4
0ac6c0  LAB_0ac6c0: mov 0xd070,r12
0ac6c4  LAB_0ac6c4: mov r12,0xf71e
0ac6c8  mov r14,0xd070
0ac6cc  shl r14,#0x1
0ac6ce  mulu r12,r14
0ac6d0  mov r12,0xfe0c
0ac6d4  mov r13,0xff1c
0ac6d8  mov 0xf720,r12
0ac6dc  mov r13,0xd06e
0ac6e0  jmpr cc_NE,0x0ac6e6
0ac6e2  bclr 0xfd28.0x3
0ac6e4  rets
0ac6e6  LAB_0ac6e6: bset 0xfd28.0x3
0ac6e8  rets
*/
