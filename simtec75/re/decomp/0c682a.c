// sens_map_diag_10ms @ 0c682a  (524 bytes)

/* P0105: ADC range 80..881, key-on, full-throttle and overrun plausibility; fallback flag FD56.10
   replaces MAP with the model pressure */

void sens_map_diag_10ms(void)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  short sVar4;
  
  if ((v_pwr_flags & 0x800) == 0) {
    return;
  }
  if (((v_misf_map_flags & 8) == 0) &&
     (uVar3 = lib_sub_sat_u16(v_air_thr_wot,c_map_wot_thr_margin), uVar3 <= v_thr_angle)) {
    v_map_thr_ok_cnt = 0;
    v_misf_map_flags = v_misf_map_flags & 0xfffb | 8;
  }
  else {
    uVar3 = lib_sub_sat_u16(v_air_thr_wot,c_map_wot_thr_margin);
    if (v_thr_angle < uVar3) {
      v_misf_map_flags = v_misf_map_flags & 0xfff7;
    }
  }
  sVar4 = lib_add_u16_s16_sat_s16((ushort)c_map_overrun_tq_margin << 3,v_tq_min_ind);
  if (((v_misf_map_flags & 0x10) == 0) && (v_tq_air_req_ind <= sVar4)) {
    v_map_grad_ok_cnt = 0;
    v_misf_map_flags = v_misf_map_flags & 0xfffd | 0x10;
  }
  else if (sVar4 < v_tq_air_req_ind) {
    v_misf_map_flags = v_misf_map_flags & 0xffef;
  }
  if (v_map_diag_delay != '\0') {
    v_map_diag_delay = v_map_diag_delay + -1;
  }
  if (v_map_adc < c_map_adc_min) {
    v_air_sens_flags = v_air_sens_flags & 0xc7ff | 0x4000;
    obd_fault_report_deb(5,2);
  }
  else if (c_map_adc_max < v_map_adc) {
    v_air_sens_flags = v_air_sens_flags & 0xc7ff | 0x4000;
    obd_fault_report_deb(5,1);
  }
  else {
    uVar3 = v_air_sens_flags & 0xbfff;
    uVar1 = v_air_sens_flags & 0x400;
    v_air_sens_flags = uVar3;
    if (((uVar1 == 0) || (cVar2 = obd_fault_get_symptom(5), cVar2 != '\x01')) &&
       (((v_air_sens_flags & 0x400) == 0 || (cVar2 = obd_fault_get_symptom(5), cVar2 != '\x02')))) {
      if (v_thr_limp_level != '\0') {
        cVar2 = obd_fault_get_symptom(5);
        if ((cVar2 == '\x04') && ((v_flt_present_bits & 0x20) == 0)) {
          obd_fault_report_deb(5,0);
          v_flt_present_bits = v_flt_present_bits & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
          v_air_sens_flags = v_air_sens_flags & 0xc7ff;
        }
        goto LAB_0c6a14;
      }
      if (((((v_misf_map_flags & 1) != 0) && ((v_crk_flags & 0x40) == 0)) &&
          ((v_flt_present_bits & 2) == 0)) &&
         ((v_map_diag_delay == '\0' && (v_vehicle_speed <= c_map_keyon_vmax)))) {
        if (v_map_pres_raw < c_map_keyon_min) {
          v_air_sens_flags = v_air_sens_flags | 0x2000;
        }
        else {
          v_air_sens_flags = v_air_sens_flags & 0xdfff;
        }
      }
      if ((((v_crk_flags & 0x20) != 0) && ((DAT_00fda4 & 0x1000) == 0)) &&
         (((DAT_00fda4 & 0x2000) == 0 &&
          ((((v_flt_present_bits & 4) == 0 && ((v_misf_map_flags & 2) != 0)) &&
           ((v_misf_map_flags & 4) != 0)))))) {
        uVar3 = lib_sub_sat_u16(v_air_thr_wot,c_map_wot_thr_margin);
        if ((((v_rpm32 < c_map_wot_rpm_max) && (uVar3 <= v_thr_angle)) &&
            (v_air_p_man < c_map_wot_model_max)) && ((v_cru_flags2 & 0x1000) == 0)) {
          if (v_map_pres_raw < c_map_wot_min) {
            v_air_sens_flags = v_air_sens_flags | 0x1000;
          }
          else {
            v_air_sens_flags = v_air_sens_flags & 0xcfff;
          }
        }
        if (((c_map_overrun_rpm_min < v_rpm32) && (v_thr_angle < c_map_overrun_thr_max)) &&
           ((c_map_overrun_model_min < v_air_p_man &&
            ((v_tq_air_req_ind <= sVar4 && (c_map_overrun_ect_min <= v_ect)))))) {
          if (c_map_overrun_max < v_map_pres_raw) {
            v_air_sens_flags = v_air_sens_flags | 0x800;
          }
          else {
            v_air_sens_flags = v_air_sens_flags & 0xd7ff;
          }
        }
      }
      if ((((v_air_sens_flags & 0x800) != 0) || ((v_air_sens_flags & 0x1000) != 0)) ||
         ((v_air_sens_flags & 0x2000) != 0)) {
        obd_fault_report_deb(5,4);
        goto LAB_0c69ee;
      }
      cVar2 = obd_fault_get_symptom(5);
      if (cVar2 != '\x04') goto LAB_0c6a14;
    }
    obd_fault_report_deb(5,0);
  }
LAB_0c69ee:
  v_flt_present_bits = v_flt_present_bits & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
LAB_0c6a14:
  uVar3 = obd_fault_get_entry_ptr(5);
  if (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) == '\0') {
    v_air_sens_flags = v_air_sens_flags & 0xfbff;
  }
  else {
    v_air_sens_flags = v_air_sens_flags | 0x400;
  }
  if (((v_air_sens_flags & 0x400) != 0) && ((v_air_sens_flags & 0x8000) == 0)) {
    v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
  }
  v_air_sens_flags = v_air_sens_flags & 0x7fff | ((v_air_sens_flags & 0x400) >> 10) << 0xf;
  return;
}


/* ---- disassembly ----
0c682a  mov [-r0],r8
0c682c  jb 0xfd8a.0xb,0x0c6834
0c6830  jmpa cc_UC,0x0c6a32
0c6834  LAB_0c6834: jb 0xfd58.0x3,0x0c6854
0c6838  mov r12,0xd75c
0c683c  mov r13,0x7e0
0c6840  calls 0x0a4eb2
0c6844  cmp r4,0xd0bc
0c6848  jmpr cc_UGT,0x0c6854
0c684a  movb 0xca91,0xff1c
0c684e  bclr 0xfd58.0x2
0c6850  bset 0xfd58.0x3
0c6852  jmpr cc_UC,0x0c6868
0c6854  LAB_0c6854: mov r12,0xd75c
0c6858  mov r13,0x7e0
0c685c  calls 0x0a4eb2
0c6860  cmp r4,0xd0bc
0c6864  jmpr cc_ULE,0x0c6868
0c6866  bclr 0xfd58.0x3
0c6868  LAB_0c6868: movbz r12,0x3e1
0c686c  shl r12,#0x3
0c686e  mov r13,0xe54e
0c6872  calls 0x0a4280
0c6876  mov r8,r4
0c6878  jb 0xfd58.0x4,0x0c688c
0c687c  cmp r8,0xe50c
0c6880  jmpr cc_SLT,0x0c688c
0c6882  movb 0xca90,0xff1c
0c6886  bclr 0xfd58.0x1
0c6888  bset 0xfd58.0x4
0c688a  jmpr cc_UC,0x0c6894
0c688c  LAB_0c688c: cmp r8,0xe50c
0c6890  jmpr cc_SGE,0x0c6894
0c6892  bclr 0xfd58.0x4
0c6894  LAB_0c6894: movb RL1,0xca8e
0c6898  jmpr cc_EQ,0x0c689e
0c689a  addb 0xca8e,0xff1e
0c689e  LAB_0c689e: mov r12,0xe0dc
0c68a2  cmp r12,0x814
0c68a6  jmpr cc_NC,0x0c68bc
0c68a8  bset 0xfd56.0xe
0c68aa  bclr 0xfd56.0xc
0c68ac  bclr 0xfd56.0xb
0c68ae  bclr 0xfd56.0xd
0c68b0  mov r12,#0x5
0c68b2  mov r13,#0x2
0c68b4  calls 0x0b6b68
0c68b8  jmpa cc_UC,0x0c69ee
0c68bc  LAB_0c68bc: mov r12,0xe0dc
0c68c0  cmp r12,0x812
0c68c4  jmpr cc_ULE,0x0c68da
0c68c6  bset 0xfd56.0xe
0c68c8  bclr 0xfd56.0xc
0c68ca  bclr 0xfd56.0xb
0c68cc  bclr 0xfd56.0xd
0c68ce  mov r12,#0x5
0c68d0  mov r13,#0x1
0c68d2  calls 0x0b6b68
0c68d6  jmpa cc_UC,0x0c69ee
0c68da  LAB_0c68da: bclr 0xfd56.0xe
0c68dc  jnb 0xfd56.0xa,0x0c68ec
0c68e0  mov r12,#0x5
0c68e2  calls 0x0b7460
0c68e6  cmpb RL4,#0x1
0c68e8  jmpa cc_EQ,0x0c69e6
0c68ec  LAB_0c68ec: jnb 0xfd56.0xa,0x0c68fc
0c68f0  mov r12,#0x5
0c68f2  calls 0x0b7460
0c68f6  cmpb RL4,#0x2
0c68f8  jmpa cc_EQ,0x0c69e6
0c68fc  LAB_0c68fc: movb RL1,0xc804
0c6900  jmpa cc_NE,0x0c69f4
0c6904  jnb 0xfd58.0x0,0x0c6930
0c6908  jb 0xfd8c.0x6,0x0c6930
0c690c  jb 0xfd9e.0x1,0x0c6930
0c6910  movb RL2,0xca8e
0c6914  jmpr cc_NE,0x0c6930
0c6916  movb RL3,0xcbc6
0c691a  cmpb RL3,0x43a
0c691e  jmpr cc_UGT,0x0c6930
0c6920  mov r12,0xe0de
0c6924  cmp r12,0x64e
0c6928  jmpr cc_NC,0x0c692e
0c692a  bset 0xfd56.0xd
0c692c  jmpr cc_UC,0x0c6930
0c692e  LAB_0c692e: bclr 0xfd56.0xd
0c6930  LAB_0c6930: jnb 0xfd8c.0x5,0x0c69c6
0c6934  jb 0xfda4.0xc,0x0c69c6
0c6938  jb 0xfda4.0xd,0x0c69c6
0c693c  jb 0xfd9e.0x2,0x0c69c6
0c6940  jnb 0xfd58.0x1,0x0c69c6
0c6944  jnb 0xfd58.0x2,0x0c69c6
0c6948  mov r12,0xd75c
0c694c  mov r13,0x7e0
0c6950  calls 0x0a4eb2
0c6954  mov r12,r4
0c6956  movb RL1,0xcada
0c695a  cmpb RL1,0x248
0c695e  jmpr cc_NC,0x0c6986
0c6960  cmp r12,0xd0bc
0c6964  jmpr cc_UGT,0x0c6986
0c6966  mov r12,0xd702
0c696a  cmp r12,0x648
0c696e  jmpr cc_NC,0x0c6986
0c6970  jb 0xfd3e.0xc,0x0c6986
0c6974  mov r13,0xe0de
0c6978  cmp r13,0x650
0c697c  jmpr cc_NC,0x0c6982
0c697e  bset 0xfd56.0xc
0c6980  jmpr cc_UC,0x0c6986
0c6982  LAB_0c6982: bclr 0xfd56.0xc
0c6984  bclr 0xfd56.0xd
0c6986  LAB_0c6986: movb RL1,0xcada
0c698a  cmpb RL1,0x247
0c698e  jmpr cc_ULE,0x0c69c6
0c6990  mov r12,0xd0bc
0c6994  cmp r12,0x7e8
0c6998  jmpr cc_NC,0x0c69c6
0c699a  mov r13,0xd702
0c699e  cmp r13,0x64a
0c69a2  jmpr cc_ULE,0x0c69c6
0c69a4  cmp r8,0xe50c
0c69a8  jmpr cc_SLT,0x0c69c6
0c69aa  movb RL2,0xcb55
0c69ae  cmpb RL2,0x384
0c69b2  jmpr cc_C,0x0c69c6
0c69b4  mov r8,0xe0de
0c69b8  cmp r8,0x64c
0c69bc  jmpr cc_ULE,0x0c69c2
0c69be  bset 0xfd56.0xb
0c69c0  jmpr cc_UC,0x0c69c6
0c69c2  LAB_0c69c2: bclr 0xfd56.0xb
0c69c4  bclr 0xfd56.0xd
0c69c6  LAB_0c69c6: jb 0xfd56.0xb,0x0c69d2
0c69ca  jb 0xfd56.0xc,0x0c69d2
0c69ce  jnb 0xfd56.0xd,0x0c69dc
0c69d2  LAB_0c69d2: mov r12,#0x5
0c69d4  mov r13,#0x4
0c69d6  calls 0x0b6b68
0c69da  jmpr cc_UC,0x0c69ee
0c69dc  LAB_0c69dc: mov r12,#0x5
0c69de  calls 0x0b7460
0c69e2  cmpb RL4,#0x4
0c69e4  jmpr cc_NE,0x0c6a14
0c69e6  LAB_0c69e6: mov r12,#0x5
0c69e8  mov r13,#0x0
0c69ea  calls 0x0b6b68
0c69ee  LAB_0c69ee: bmov 0xfd9e.0x5,0xfd9c.0x1
0c69f2  jmpr cc_UC,0x0c6a14
0c69f4  LAB_0c69f4: mov r12,#0x5
0c69f6  calls 0x0b7460
0c69fa  cmpb RL4,#0x4
0c69fc  jmpr cc_NE,0x0c6a14
0c69fe  jb 0xfd9e.0x5,0x0c6a14
0c6a02  mov r12,#0x5
0c6a04  mov r13,#0x0
0c6a06  calls 0x0b6b68
0c6a0a  bmov 0xfd9e.0x5,0xfd9c.0x1
0c6a0e  bclr 0xfd56.0xc
0c6a10  bclr 0xfd56.0xb
0c6a12  bclr 0xfd56.0xd
0c6a14  LAB_0c6a14: mov r12,#0x5
0c6a16  calls 0x0b7484
0c6a1a  movb RL1,[r4]
0c6a1c  jmpr cc_EQ,0x0c6a22
0c6a1e  bset 0xfd56.0xa
0c6a20  jmpr cc_UC,0x0c6a24
0c6a22  LAB_0c6a22: bclr 0xfd56.0xa
0c6a24  LAB_0c6a24: jnb 0xfd56.0xa,0x0c6a2e
0c6a28  jb 0xfd56.0xf,0x0c6a2e
0c6a2c  bset 0xfd44.0x7
0c6a2e  LAB_0c6a2e: bmov 0xfd56.0xf,0xfd56.0xa
0c6a32  LAB_0c6a32: mov r8,[r0+]
0c6a34  rets
*/
