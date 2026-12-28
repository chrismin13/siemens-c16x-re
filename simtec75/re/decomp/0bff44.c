// air_maf_range_diag @ 0bff44  (144 bytes)

/* MAF range check P0100; D6D0 is not a fitted sensor on this car (704A5=0) */

void air_maf_range_diag(void)

{
  ushort uVar1;
  
  if (((((v_eng_flags & 2) == 0) && ((v_eng_flags & 1) == 0)) && ((v_pwr_flags & 0x8000) == 0)) &&
     (uVar1 = obd_fault_get_entry_ptr(0x2a), *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\0'))
  {
    if (v_air_maf_flow < c_maf_hi_thr) {
      if (v_air_maf_flow < c_maf_lo_thr) {
        if ((v_rpm32 <= c_maf_lo_min_rpm32) ||
           ((v_thr_angle_b <= c_maf_lo_thr_min && ((v_tps_start_flags & 0x100) == 0))))
        goto LAB_0bffa4;
        obd_fault_report_deb(4,2);
      }
      else {
        obd_fault_report_deb(4,0);
      }
    }
    else {
      obd_fault_report_deb(4,1);
    }
    v_flt_present_bits = v_flt_present_bits & 0xffef | ((v_flt_status_tmp & 2) >> 1) << 4;
  }
LAB_0bffa4:
  uVar1 = obd_fault_get_entry_ptr(4);
  if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\0') {
    v_air_flags = v_air_flags & 0xffef;
    v_maf_flt_ticks = 0;
  }
  else {
    v_air_flags = v_air_flags | 0x10;
    v_maf_flt_ticks = lib_add_sat_u16(v_maf_flt_ticks,1);
  }
  if ((bool)((byte)((v_air_flags & 0x10) >> 4) ^ (byte)((v_air_flags & 0x20) >> 5))) {
    v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
  }
  v_air_flags = v_air_flags & 0xffdf | ((v_air_flags & 0x10) >> 4) << 5;
  return;
}


/* ---- disassembly ----
0bff44  jb 0xfdbe.0x1,0x0bffa4
0bff48  jb 0xfdbe.0x0,0x0bffa4
0bff4c  jb 0xfd8a.0xf,0x0bffa4
0bff50  mov r12,#0x2a
0bff54  calls 0x0b7484
0bff58  movb RL1,[r4]
0bff5a  jmpr cc_NE,0x0bffa4
0bff5c  mov r12,0xd6d0
0bff60  cmp r12,0x636
0bff64  jmpr cc_NC,0x0bff98
0bff66  cmp r12,0x638
0bff6a  jmpr cc_NC,0x0bff8e
0bff6c  movb RL1,0xcada
0bff70  cmpb RL1,0x28d
0bff74  jmpr cc_ULE,0x0bffa4
0bff76  movb RL2,0xc1f6
0bff7a  cmpb RL2,0x3d8
0bff7e  jmpr cc_UGT,0x0bff84
0bff80  jnb 0xfd6a.0x8,0x0bffa4
0bff84  LAB_0bff84: mov r12,#0x4
0bff86  mov r13,#0x2
0bff88  calls 0x0b6b68
0bff8c  jmpr cc_UC,0x0bffa0
0bff8e  LAB_0bff8e: mov r12,#0x4
0bff90  mov r13,#0x0
0bff92  calls 0x0b6b68
0bff96  jmpr cc_UC,0x0bffa0
0bff98  LAB_0bff98: mov r12,#0x4
0bff9a  mov r13,#0x1
0bff9c  calls 0x0b6b68
0bffa0  LAB_0bffa0: bmov 0xfd9e.0x4,0xfd9c.0x1
0bffa4  LAB_0bffa4: mov r12,#0x4
0bffa6  calls 0x0b7484
0bffaa  movb RL1,[r4]
0bffac  jmpr cc_EQ,0x0bffc0
0bffae  bset 0xfd54.0x4
0bffb0  mov r12,0xd6d8
0bffb4  mov r13,#0x1
0bffb6  calls 0x0a42e6
0bffba  mov 0xd6d8,r4
0bffbe  jmpr cc_UC,0x0bffc6
0bffc0  LAB_0bffc0: bclr 0xfd54.0x4
0bffc2  mov 0xd6d8,0xff1c
0bffc6  LAB_0bffc6: bcmp 0xfd54.0x4,0xfd54.0x5
0bffca  jmpr cc_NN,0x0bffce
0bffcc  bset 0xfd44.0x7
0bffce  LAB_0bffce: bmov 0xfd54.0x5,0xfd54.0x4
0bffd2  rets
*/
