// obd_outputs_diag_a @ 0da954  (910 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CORRECTS obd_outputs_diag_a in 13_0dc.tsv: P0135 (0x6E) checks FRONT heater 0xD6C8/0xD6CA (not
   B1S2); also P0443 purge (0x32), fans (0x2C/2E), swirl P2008/10/15 (0x36-38) */

void obd_outputs_diag_a(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 uVar3;
  char cVar4;
  ushort uVar5;
  
  if (((((v_pwr_flags & 0x800) != 0) && ((v_eng_flags & 2) == 0)) && ((v_eng_flags & 1) == 0)) &&
     (((v_pump_off_req == '\0' && (c_outdiag_ubatt_min <= v_ubatt)) &&
      ((v_ubatt <= c_outdiag_ubatt_max &&
       ((c_o2h_front_diag_duty_min <= v_o2h_front_duty &&
        (v_o2h_front_duty <= c_o2h_front_diag_duty_max)))))))) {
    if (((v_odrvA_diag01 & 0x200) == 0) ||
       ((v_o2h_front_state == 1 && (v_exh_temp <= c_o2h_front_exh_max)))) {
      if ((v_odrvA_diag00 & 0x200) == 0) {
        if ((v_odrvA_diag10 & 0x200) == 0) {
          uVar3 = 0;
        }
        else {
          uVar3 = 3;
        }
      }
      else {
        uVar3 = 2;
      }
    }
    else {
      uVar3 = 1;
    }
    obd_fault_report_deb(0x6e,uVar3);
    DAT_00fdaa = DAT_00fdaa & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
  }
  if (((0x61 < v_ubatt) && (c_evap_duty_diag_min <= v_evap_valve_duty)) &&
     (v_evap_valve_duty <= _c_evap_duty_diag_max)) {
    if ((v_odrvA_diag01 & 0x2000) == 0) {
      if ((v_odrvA_diag00 & 0x2000) == 0) {
        if ((v_odrvA_diag10 & 0x2000) == 0) {
          uVar3 = 0;
        }
        else {
          uVar3 = 3;
        }
      }
      else {
        uVar3 = 2;
      }
    }
    else {
      uVar3 = 1;
    }
    obd_fault_report_deb(0x32,uVar3);
    DAT_00fda4 = DAT_00fda4 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
  }
  if ((DAT_00fd74 & 0x40) == 0) {
    obd_dtc_clear(0x2c);
LAB_0daac8:
    obd_dtc_clear(0x2e);
  }
  else {
    if ((DAT_00fd76 & 4) == 0) {
      obd_dtc_clear(0x2c);
    }
    else if ((((DAT_00fd76 & 0x200) != 0) || ((DAT_00fda2 & 0x1000) == 0)) &&
            ((v_odrvA_diag01 & v_odrvA_diag00 & 0x80) == 0)) {
      if ((v_odrvA_diag01 & 0x80) == 0) {
        if (((v_odrvA_diag00 | v_odrvA_diag10) & 0x80) == 0) {
          uVar3 = 0;
        }
        else {
          uVar3 = 3;
        }
      }
      else {
        uVar3 = 1;
      }
      obd_fault_report_deb(0x2c,uVar3);
      DAT_00fda2 = DAT_00fda2 & 0xefff | ((v_flt_status_tmp & 2) >> 1) << 0xc;
    }
    if ((DAT_00fd76 & 0x10) == 0) goto LAB_0daac8;
    if (((DAT_00fda2 & 0x4000) == 0) && ((v_odrvA_diag01 & v_odrvA_diag00 & 4) == 0)) {
      if ((v_odrvA_diag01 & 4) == 0) {
        if (((v_odrvA_diag00 | v_odrvA_diag10) & 4) == 0) {
          uVar3 = 0;
        }
        else {
          uVar3 = 3;
        }
      }
      else {
        uVar3 = 1;
      }
      obd_fault_report_deb(0x2e,uVar3);
      DAT_00fda2 = DAT_00fda2 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
    }
  }
  DAT_00e752 = DAT_00f9b4 & 0x3ff;
  if (((v_eng_fc_flags & 0x1000) == 0) && ((v_eng_flags & 1) != 0)) goto LAB_0dacc6;
  if (c_swirl_adc_thr < DAT_00e752) {
    DAT_00fd82 = DAT_00fd82 | 4;
  }
  else {
    DAT_00fd82 = DAT_00fd82 & 0xfffb;
  }
  if ((bool)((byte)((DAT_00fd82 & 4) >> 2) ^ (byte)((DAT_00fd7a & 4) >> 2))) {
    if (DAT_00cc17 < c_swirl_diag_deb) {
      DAT_00cc17 = DAT_00cc17 + 1;
    }
    else {
      obd_fault_report_deb(0x38,4);
      DAT_00fda4 = DAT_00fda4 & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
    }
  }
  else {
    obd_fault_report_deb(0x38,0);
    DAT_00fda4 = DAT_00fda4 & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
    DAT_00cc17 = 0;
  }
  if (DAT_00cbde != '\0') {
    DAT_00cbde = DAT_00cbde + -1;
    goto LAB_0dacc6;
  }
  if (((v_odrvA_diag01 & v_odrvA_diag00 & 0x8000) != 0) ||
     ((v_odrvA_diag00 & v_odrvA_diag10 & 0x8000) != 0)) goto LAB_0dacc6;
  if ((v_odrvA_diag01 & 0x8000) == 0) {
    if (((v_odrvA_diag00 & 0x8000) == 0) && ((v_odrvA_diag10 & 0x8000) == 0)) {
      cVar4 = obd_fault_get_symptom(0x37);
      if ((cVar4 == '\0') && (cVar4 = obd_fault_get_symptom(0x36), cVar4 == '\0')) {
        cVar4 = '\0';
      }
      else {
        cVar4 = '\x01';
      }
      if (((DAT_00fd82 & 1) == 0) &&
         ((((DAT_00fdcc & 8) != 0 &&
           (((cVar4 == '\x03' && ((DAT_00fd82 & 2) != 0)) || (cVar4 == '\x01')))) ||
          ((cVar4 != '\x03' && (cVar4 != '\x01')))))) {
        obd_fault_report_deb(0x37,0);
        DAT_00fda4 = DAT_00fda4 & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
        obd_fault_report_deb(0x36,0);
        DAT_00fda4 = DAT_00fda4 & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
      }
      if ((((DAT_00fdcc & 8) != 0) || ((DAT_00fd82 & 1) == 0)) ||
         (uVar5 = obd_fault_get_entry_ptr(0x36),
         *(char *)((uint3)(uVar5 & 0x3fff) + 0x70000) == '\0')) goto LAB_0dacc6;
      if ((DAT_00fda4 & 0x40) == 0) goto LAB_0dacb2;
      obd_fault_report_deb(0x36,0);
    }
    else {
      if ((DAT_00fdcc & 8) == 0) {
        DAT_00fd82 = DAT_00fd82 & 0xfffd | 1;
        obd_fault_report_deb(0x36,3);
        uVar1 = (v_flt_status_tmp & 2) >> 1;
        uVar5 = DAT_00fda4 & 0xffbf | uVar1 << 6;
        uVar2 = DAT_00fda4 & 0x80;
        DAT_00fda4 = uVar5;
        if ((uVar2 != 0) && (uVar1 != 0)) {
          obd_fault_report(0x37,0);
          DAT_00fda4 = DAT_00fda4 & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
        }
        goto LAB_0dacc6;
      }
      DAT_00fd82 = DAT_00fd82 & 0xfffe | 2;
      uVar5 = obd_fault_get_entry_ptr(0x37);
      if (*(char *)((uint3)(uVar5 & 0x3fff) + 0x70000) != '\0') {
        if ((DAT_00fda4 & 0x80) == 0) {
          obd_fault_report(0x37,0);
        }
        else {
          obd_fault_report_deb(0x37,0);
        }
        DAT_00fda4 = DAT_00fda4 & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
      }
      obd_fault_report_deb(0x36,3);
    }
  }
  else {
    if (((DAT_00fd82 & 2) != 0) &&
       (uVar5 = obd_fault_get_entry_ptr(0x36), *(char *)((uint3)(uVar5 & 0x3fff) + 0x70000) != '\0')
       ) {
      if ((DAT_00fda4 & 0x40) == 0) {
        obd_fault_report(0x36,0);
      }
      else {
        obd_fault_report_deb(0x36,0);
      }
      DAT_00fda4 = DAT_00fda4 & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
    }
    obd_fault_report_deb(0x37,1);
    uVar1 = (v_flt_status_tmp & 2) >> 1;
    uVar5 = DAT_00fda4 & 0xff7f | uVar1 << 7;
    uVar2 = DAT_00fda4 & 0x40;
    DAT_00fda4 = uVar5;
    if ((uVar2 == 0) || (uVar1 == 0)) goto LAB_0dacc6;
LAB_0dacb2:
    obd_fault_report(0x36,0);
  }
  DAT_00fda4 = DAT_00fda4 & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
LAB_0dacc6:
  if ((((DAT_00fda4 & 0x80) == 0) && ((DAT_00fda4 & 0x40) == 0)) && ((DAT_00fda4 & 0x100) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  DAT_00fd82 = DAT_00fd82 & 0xfff7 | ((PSW & 0x40) >> 6) << 3;
  return;
}


/* ---- disassembly ----
0da954  mov [-r0],r6
0da956  jnb 0xfd8a.0xb,0x0da9d8
0da95a  jb 0xfdbe.0x1,0x0da9d8
0da95e  jb 0xfdbe.0x0,0x0da9d8
0da962  movb RL1,0xcbd2
0da966  jmpa cc_NE,0x0da9d8
0da96a  movb RL2,0xcd3a
0da96e  cmpb RL2,0x418
0da972  jmpa cc_C,0x0da9d8
0da976  movb RL2,0xcd3a
0da97a  cmpb RL2,0x40f
0da97e  jmpr cc_UGT,0x0da9d8
0da980  movb RL2,0xd6ca
0da984  cmpb RL2,0x2c2
0da988  jmpr cc_C,0x0da9d8
0da98a  cmpb RL2,0x2c1
0da98e  jmpr cc_UGT,0x0da9d8
0da990  mov r12,0xf914
0da994  jnb r12.0x9,0x0da9ae
0da998  mov r12,0xd6c8
0da99c  cmp r12,#0x1
0da99e  jmpr cc_NE,0x0da9aa
0da9a0  mov r13,0xe458
0da9a4  cmp r13,0x790
0da9a8  jmpr cc_ULE,0x0da9ae
0da9aa  LAB_0da9aa: movb RL1,#0x1
0da9ac  jmpr cc_UC,0x0da9c8
0da9ae  LAB_0da9ae: mov r6,0xf918
0da9b2  jnb r6.0x9,0x0da9ba
0da9b6  movb RL1,#0x2
0da9b8  jmpr cc_UC,0x0da9c8
0da9ba  LAB_0da9ba: mov r6,0xf91c
0da9be  jnb r6.0x9,0x0da9c6
0da9c2  movb RL1,#0x3
0da9c4  jmpr cc_UC,0x0da9c8
0da9c6  LAB_0da9c6: movb RL1,#0x0
0da9c8  LAB_0da9c8: mov r12,#0x6e
0da9cc  mov r6,r1
0da9ce  movbz r13,RL1
0da9d0  calls 0x0b6b68
0da9d4  bmov 0xfdaa.0xe,0xfd9c.0x1
0da9d8  LAB_0da9d8: movb RL6,0xcd3a
0da9dc  cmpb RL6,#0x62
0da9e0  jmpr cc_C,0x0daa28
0da9e2  mov r6,0xd070
0da9e6  cmp r6,0xc6
0da9ea  jmpr cc_C,0x0daa28
0da9ec  cmp r6,0xc4
0da9f0  jmpr cc_UGT,0x0daa28
0da9f2  mov r12,0xf914
0da9f6  jnb r12.0xd,0x0da9fe
0da9fa  movb RL1,#0x1
0da9fc  jmpr cc_UC,0x0daa18
0da9fe  LAB_0da9fe: mov r6,0xf918
0daa02  jnb r6.0xd,0x0daa0a
0daa06  movb RL1,#0x2
0daa08  jmpr cc_UC,0x0daa18
0daa0a  LAB_0daa0a: mov r6,0xf91c
0daa0e  jnb r6.0xd,0x0daa16
0daa12  movb RL1,#0x3
0daa14  jmpr cc_UC,0x0daa18
0daa16  LAB_0daa16: movb RL1,#0x0
0daa18  LAB_0daa18: mov r12,#0x32
0daa1c  mov r6,r1
0daa1e  movbz r13,RL1
0daa20  calls 0x0b6b68
0daa24  bmov 0xfda4.0x2,0xfd9c.0x1
0daa28  LAB_0daa28: jnb 0xfd74.0x6,0x0daac0
0daa2c  jnb 0xfd76.0x2,0x0daa74
0daa30  jb 0xfd76.0x9,0x0daa38
0daa34  jb 0xfda2.0xc,0x0daa7c
0daa38  LAB_0daa38: mov r6,0xf914
0daa3c  and r6,0xf918
0daa40  jb r6.0x7,0x0daa7c
0daa44  mov r6,0xf914
0daa48  jnb r6.0x7,0x0daa50
0daa4c  movb RL1,#0x1
0daa4e  jmpr cc_UC,0x0daa62
0daa50  LAB_0daa50: mov r6,0xf918
0daa54  or r6,0xf91c
0daa58  jnb r6.0x7,0x0daa60
0daa5c  movb RL1,#0x3
0daa5e  jmpr cc_UC,0x0daa62
0daa60  LAB_0daa60: movb RL1,#0x0
0daa62  LAB_0daa62: mov r12,#0x2c
0daa66  mov r6,r1
0daa68  movbz r13,RL1
0daa6a  calls 0x0b6b68
0daa6e  bmov 0xfda2.0xc,0xfd9c.0x1
0daa72  jmpr cc_UC,0x0daa7c
0daa74  LAB_0daa74: mov r12,#0x2c
0daa78  calls 0x0b75cc
0daa7c  LAB_0daa7c: jnb 0xfd76.0x4,0x0daac8
0daa80  jb 0xfda2.0xe,0x0daad0
0daa84  mov r6,0xf914
0daa88  and r6,0xf918
0daa8c  jb r6.0x2,0x0daad0
0daa90  mov r6,0xf914
0daa94  jnb r6.0x2,0x0daa9c
0daa98  movb RL1,#0x1
0daa9a  jmpr cc_UC,0x0daaae
0daa9c  LAB_0daa9c: mov r6,0xf918
0daaa0  or r6,0xf91c
0daaa4  jnb r6.0x2,0x0daaac
0daaa8  movb RL1,#0x3
0daaaa  jmpr cc_UC,0x0daaae
0daaac  LAB_0daaac: movb RL1,#0x0
0daaae  LAB_0daaae: mov r12,#0x2e
0daab2  mov r6,r1
0daab4  movbz r13,RL1
0daab6  calls 0x0b6b68
0daaba  bmov 0xfda2.0xe,0xfd9c.0x1
0daabe  jmpr cc_UC,0x0daad0
0daac0  LAB_0daac0: mov r12,#0x2c
0daac4  calls 0x0b75cc
0daac8  LAB_0daac8: mov r12,#0x2e
0daacc  calls 0x0b75cc
0daad0  LAB_0daad0: mov r6,0xf9b4
0daad4  and r6,#0x3ff
0daad8  mov 0xe752,r6
0daadc  jb 0xfd80.0xc,0x0daae8
0daae0  jnb 0xfdbe.0x0,0x0daae8
0daae4  jmpa cc_UC,0x0dacc6
0daae8  LAB_0daae8: mov r6,0xe752
0daaec  cmp r6,0x81c
0daaf0  jmpr cc_ULE,0x0daaf6
0daaf2  bset 0xfd82.0x2
0daaf4  jmpr cc_UC,0x0daaf8
0daaf6  LAB_0daaf6: bclr 0xfd82.0x2
0daaf8  LAB_0daaf8: bcmp 0xfd82.0x2,0xfd7a.0x2
0daafc  jmpr cc_NN,0x0dab1e
0daafe  movb RL6,0xcc17
0dab02  cmpb RL6,0x2fd
0dab06  jmpr cc_C,0x0dab18
0dab08  mov r12,#0x38
0dab0c  mov r13,#0x4
0dab0e  calls 0x0b6b68
0dab12  bmov 0xfda4.0x8,0xfd9c.0x1
0dab16  jmpr cc_UC,0x0dab30
0dab18  LAB_0dab18: subb 0xcc17,0xff1e
0dab1c  jmpr cc_UC,0x0dab30
0dab1e  LAB_0dab1e: mov r12,#0x38
0dab22  mov r13,#0x0
0dab24  calls 0x0b6b68
0dab28  bmov 0xfda4.0x8,0xfd9c.0x1
0dab2c  movb 0xcc17,0xff1c
0dab30  LAB_0dab30: movb RL6,0xcbde
0dab34  jmpa cc_NE,0x0dacc2
0dab38  mov r12,0xf914
0dab3c  and r12,0xf918
0dab40  jnb r12.0xf,0x0dab48
0dab44  jmpa cc_UC,0x0dacc6
0dab48  LAB_0dab48: mov r12,0xf918
0dab4c  and r12,0xf91c
0dab50  jnb r12.0xf,0x0dab58
0dab54  jmpa cc_UC,0x0dacc6
0dab58  LAB_0dab58: mov r12,0xf914
0dab5c  jnb r12.0xf,0x0dabb0
0dab60  jnb 0xfd82.0x1,0x0dab8e
0dab64  mov r12,#0x36
0dab68  calls 0x0b7484
0dab6c  movb RL6,[r4]
0dab6e  jmpr cc_EQ,0x0dab8e
0dab70  jnb 0xfda4.0x6,0x0dab80
0dab74  mov r12,#0x36
0dab78  mov r13,#0x0
0dab7a  calls 0x0b6b68
0dab7e  jmpr cc_UC,0x0dab8a
0dab80  LAB_0dab80: mov r12,#0x36
0dab84  mov r13,#0x0
0dab86  calls 0x0b6f98
0dab8a  LAB_0dab8a: bmov 0xfda4.0x6,0xfd9c.0x1
0dab8e  LAB_0dab8e: mov r12,#0x37
0dab92  mov r13,#0x1
0dab94  calls 0x0b6b68
0dab98  bmov 0xfda4.0x7,0xfd9c.0x1
0dab9c  jb 0xfda4.0x6,0x0daba4
0daba0  jmpa cc_UC,0x0dacc6
0daba4  LAB_0daba4: jb 0xfda4.0x7,0x0dabac
0daba8  jmpa cc_UC,0x0dacc6
0dabac  LAB_0dabac: jmpa cc_UC,0x0dacb2
0dabb0  LAB_0dabb0: mov r6,0xf918
0dabb4  jb r6.0xf,0x0dabc0
0dabb8  mov r6,0xf91c
0dabbc  jnb r6.0xf,0x0dac34
0dabc0  LAB_0dabc0: jb 0xfdcc.0x3,0x0dabf8
0dabc4  bset 0xfd82.0x0
0dabc6  bclr 0xfd82.0x1
0dabc8  mov r12,#0x36
0dabcc  mov r13,#0x3
0dabce  calls 0x0b6b68
0dabd2  bmov 0xfda4.0x6,0xfd9c.0x1
0dabd6  jb 0xfda4.0x7,0x0dabde
0dabda  jmpa cc_UC,0x0dacc6
0dabde  LAB_0dabde: jb 0xfda4.0x6,0x0dabe6
0dabe2  jmpa cc_UC,0x0dacc6
0dabe6  LAB_0dabe6: mov r12,#0x37
0dabea  mov r13,#0x0
0dabec  calls 0x0b6f98
0dabf0  bmov 0xfda4.0x7,0xfd9c.0x1
0dabf4  jmpa cc_UC,0x0dacc6
0dabf8  LAB_0dabf8: bset 0xfd82.0x1
0dabfa  bclr 0xfd82.0x0
0dabfc  mov r12,#0x37
0dac00  calls 0x0b7484
0dac04  movb RL6,[r4]
0dac06  jmpr cc_EQ,0x0dac26
0dac08  jnb 0xfda4.0x7,0x0dac18
0dac0c  mov r12,#0x37
0dac10  mov r13,#0x0
0dac12  calls 0x0b6b68
0dac16  jmpr cc_UC,0x0dac22
0dac18  LAB_0dac18: mov r12,#0x37
0dac1c  mov r13,#0x0
0dac1e  calls 0x0b6f98
0dac22  LAB_0dac22: bmov 0xfda4.0x7,0xfd9c.0x1
0dac26  LAB_0dac26: mov r12,#0x36
0dac2a  mov r13,#0x3
0dac2c  calls 0x0b6b68
0dac30  jmpa cc_UC,0x0dacbc
0dac34  LAB_0dac34: mov r12,#0x37
0dac38  calls 0x0b7460
0dac3c  cmpb RL4,#0x0
0dac3e  jmpr cc_NE,0x0dac4c
0dac40  mov r12,#0x36
0dac44  calls 0x0b7460
0dac48  cmpb RL4,#0x0
0dac4a  jmpr cc_EQ,0x0dac50
0dac4c  LAB_0dac4c: movb RL6,#0x1
0dac4e  jmpr cc_UC,0x0dac52
0dac50  LAB_0dac50: movb RL6,#0x0
0dac52  LAB_0dac52: mov r1,r6
0dac54  movb RL6,RL1
0dac56  jb 0xfd82.0x0,0x0dac8e
0dac5a  jnb 0xfdcc.0x3,0x0dac6a
0dac5e  cmpb RL6,#0x3
0dac60  jmpr cc_NE,0x0dac66
0dac62  jb 0xfd82.0x1,0x0dac72
0dac66  LAB_0dac66: cmpb RL6,#0x1
0dac68  jmpr cc_EQ,0x0dac72
0dac6a  LAB_0dac6a: cmpb RL6,#0x3
0dac6c  jmpr cc_EQ,0x0dac8e
0dac6e  cmpb RL6,#0x1
0dac70  jmpr cc_EQ,0x0dac8e
0dac72  LAB_0dac72: mov r12,#0x37
0dac76  mov r13,#0x0
0dac78  calls 0x0b6b68
0dac7c  bmov 0xfda4.0x7,0xfd9c.0x1
0dac80  mov r12,#0x36
0dac84  mov r13,#0x0
0dac86  calls 0x0b6b68
0dac8a  bmov 0xfda4.0x6,0xfd9c.0x1
0dac8e  LAB_0dac8e: jb 0xfdcc.0x3,0x0dacc6
0dac92  jnb 0xfd82.0x0,0x0dacc6
0dac96  mov r12,#0x36
0dac9a  calls 0x0b7484
0dac9e  movb RL6,[r4]
0daca0  jmpr cc_EQ,0x0dacc6
0daca2  jnb 0xfda4.0x6,0x0dacb2
0daca6  mov r12,#0x36
0dacaa  mov r13,#0x0
0dacac  calls 0x0b6b68
0dacb0  jmpr cc_UC,0x0dacbc
0dacb2  LAB_0dacb2: mov r12,#0x36
0dacb6  mov r13,#0x0
0dacb8  calls 0x0b6f98
0dacbc  LAB_0dacbc: bmov 0xfda4.0x6,0xfd9c.0x1
0dacc0  jmpr cc_UC,0x0dacc6
0dacc2  LAB_0dacc2: addb 0xcbde,0xff1e
0dacc6  LAB_0dacc6: jb 0xfda4.0x7,0x0dacd4
0dacca  jb 0xfda4.0x6,0x0dacd4
0dacce  jb 0xfda4.0x8,0x0dacd4
0dacd2  jmpr cc_UC,0x0dacd8
0dacd4  LAB_0dacd4: bset 0xff10.0x6
0dacd6  jmpr cc_UC,0x0dacda
0dacd8  LAB_0dacd8: bclr 0xff10.0x6
0dacda  LAB_0dacda: bmov 0xfd82.0x3,0xff10.0x6
0dacde  mov r6,[r0+]
0dace0  rets
*/
