// obd_outputs_diag_b @ 0dace2  (488 bytes)

/* CORRECTS obd_outputs_diag_b in 13_0dc.tsv: P0141 (0x71) checks REAR heater 0xF56E/0xF570 (not
   B1S1); also fan (0x2D), P0075 (0x33), A/C clutch P0645 (0x30) */

void obd_outputs_diag_b(void)

{
  undefined1 uVar1;
  char cVar2;
  
  if (((((v_pwr_flags & 0x800) != 0) && ((v_eng_flags & 2) == 0)) && ((v_eng_flags & 1) == 0)) &&
     (((v_pump_off_req == '\0' && (c_outdiag_ubatt_min <= v_ubatt)) &&
      ((v_ubatt <= c_outdiag_ubatt_max &&
       ((c_o2h_rear_diag_duty_min <= v_o2h_rear_duty &&
        (v_o2h_rear_duty <= c_o2h_rear_diag_duty_max)))))))) {
    if (((DAT_00f968 & 0x200) == 0) ||
       ((v_o2h_rear_state == 2 && (v_cat_temp_scaled <= c_o2h_rear_cat_max)))) {
      if ((DAT_00f96c & 0x200) == 0) {
        if ((DAT_00f970 & 0x200) == 0) {
          uVar1 = 0;
        }
        else {
          uVar1 = 3;
        }
      }
      else {
        uVar1 = 2;
      }
    }
    else {
      uVar1 = 1;
    }
    obd_fault_report_deb(0x71,uVar1);
    DAT_00fdac = DAT_00fdac & 0xfffd | v_flt_status_tmp & 2;
  }
  cam_sol_stage_diag();
  if ((DAT_00fd76 & 1) != 0) {
    cool_thst_diag();
  }
  if (((DAT_00fd74 & 0x40) == 0) || ((DAT_00fd76 & 8) == 0)) {
    obd_dtc_clear(0x2d);
  }
  else if (((DAT_00fda2 & 0x2000) == 0) && ((DAT_00f968 & DAT_00f96c & 0x1000) == 0)) {
    if ((DAT_00f968 & 0x1000) == 0) {
      if (((DAT_00f96c | DAT_00f970) & 0x1000) == 0) {
        uVar1 = 0;
      }
      else {
        uVar1 = 3;
      }
    }
    else {
      uVar1 = 1;
    }
    obd_fault_report_deb(0x2d,uVar1);
    DAT_00fda2 = DAT_00fda2 & 0xdfff | ((v_flt_status_tmp & 2) >> 1) << 0xd;
  }
  if (((v_eng_fc_flags & 0x1000) != 0) ||
     (((DAT_00c812 != '\0' && ((v_eng_flags & 1) != 0)) || ((v_eng_flags & 1) == 0)))) {
    if (DAT_00cbeb == '\0') {
      if (((DAT_00f968 & DAT_00f96c & 0x100) == 0) && ((DAT_00f96c & DAT_00f970 & 0x100) == 0)) {
        if ((DAT_00f968 & 0x100) == 0) {
          if (((DAT_00f96c & 0x100) == 0) && ((DAT_00f970 & 0x100) == 0)) {
            cVar2 = obd_fault_get_symptom(0x33);
            if (((((DAT_00fdd2 & 0x10) == 0) ||
                 (((cVar2 != '\x03' || ((v_eng_fc_flags & 0x8000) == 0)) && (cVar2 != '\x01')))) &&
                ((((DAT_00fdd2 & 0x10) != 0 || (cVar2 != '\x03')) ||
                 ((v_eng_fc_flags & 0x4000) == 0)))) && ((cVar2 == '\x03' || (cVar2 == '\x01'))))
            goto LAB_0dae76;
            obd_fault_report_deb(0x33,0);
          }
          else {
            if ((DAT_00fdd2 & 0x10) == 0) {
              v_eng_fc_flags = v_eng_fc_flags & 0x7fff | 0x4000;
            }
            else {
              v_eng_fc_flags = v_eng_fc_flags & 0xbfff | 0x8000;
            }
            obd_fault_report_deb(0x33,3);
          }
        }
        else {
          obd_fault_report_deb(0x33,1);
        }
        DAT_00fda4 = DAT_00fda4 & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
      }
    }
    else {
      DAT_00cbeb = DAT_00cbeb + -1;
    }
  }
LAB_0dae76:
  if ((((DAT_00fd74 & 0x800) == 0) || ((DAT_00fd74 & 0x1000) != 0)) || ((DAT_00fd74 & 0x40) == 0)) {
    obd_dtc_clear(0x30);
  }
  else if ((DAT_00f968 & DAT_00f96c & 4) == 0) {
    if ((DAT_00f968 & 4) == 0) {
      if (((DAT_00f96c | DAT_00f970) & 4) == 0) {
        uVar1 = 0;
      }
      else {
        uVar1 = 3;
      }
    }
    else {
      uVar1 = 1;
    }
    obd_fault_report_deb(0x30,uVar1);
    DAT_00fda4 = DAT_00fda4 & 0xfffe | (v_flt_status_tmp & 2) >> 1;
  }
  return;
}


/* ---- disassembly ----
0dace2  mov [-r0],r6
0dace4  jnb 0xfd8a.0xb,0x0dad66
0dace8  jb 0xfdbe.0x1,0x0dad66
0dacec  jb 0xfdbe.0x0,0x0dad66
0dacf0  movb RL1,0xcbd2
0dacf4  jmpa cc_NE,0x0dad66
0dacf8  movb RL2,0xcd3a
0dacfc  cmpb RL2,0x418
0dad00  jmpa cc_C,0x0dad66
0dad04  movb RL2,0xcd3a
0dad08  cmpb RL2,0x40f
0dad0c  jmpr cc_UGT,0x0dad66
0dad0e  movb RL2,0xf570
0dad12  cmpb RL2,0x2c0
0dad16  jmpr cc_C,0x0dad66
0dad18  cmpb RL2,0x2bf
0dad1c  jmpr cc_UGT,0x0dad66
0dad1e  mov r12,0xf968
0dad22  jnb r12.0x9,0x0dad3c
0dad26  mov r12,0xf56e
0dad2a  cmp r12,#0x2
0dad2c  jmpr cc_NE,0x0dad38
0dad2e  mov r13,0xe45c
0dad32  cmp r13,0x7ac
0dad36  jmpr cc_ULE,0x0dad3c
0dad38  LAB_0dad38: movb RL1,#0x1
0dad3a  jmpr cc_UC,0x0dad56
0dad3c  LAB_0dad3c: mov r6,0xf96c
0dad40  jnb r6.0x9,0x0dad48
0dad44  movb RL1,#0x2
0dad46  jmpr cc_UC,0x0dad56
0dad48  LAB_0dad48: mov r6,0xf970
0dad4c  jnb r6.0x9,0x0dad54
0dad50  movb RL1,#0x3
0dad52  jmpr cc_UC,0x0dad56
0dad54  LAB_0dad54: movb RL1,#0x0
0dad56  LAB_0dad56: mov r12,#0x71
0dad5a  mov r6,r1
0dad5c  movbz r13,RL1
0dad5e  calls 0x0b6b68
0dad62  bmov 0xfdac.0x1,0xfd9c.0x1
0dad66  LAB_0dad66: calls 0x0be6ee
0dad6a  jnb 0xfd76.0x0,0x0dad72
0dad6e  calls 0x0b5cc4
0dad72  LAB_0dad72: jnb 0xfd74.0x6,0x0dadba
0dad76  jnb 0xfd76.0x3,0x0dadba
0dad7a  jb 0xfda2.0xd,0x0dadc2
0dad7e  mov r6,0xf968
0dad82  and r6,0xf96c
0dad86  jb r6.0xc,0x0dadc2
0dad8a  mov r6,0xf968
0dad8e  jnb r6.0xc,0x0dad96
0dad92  movb RL1,#0x1
0dad94  jmpr cc_UC,0x0dada8
0dad96  LAB_0dad96: mov r6,0xf96c
0dad9a  or r6,0xf970
0dad9e  jnb r6.0xc,0x0dada6
0dada2  movb RL1,#0x3
0dada4  jmpr cc_UC,0x0dada8
0dada6  LAB_0dada6: movb RL1,#0x0
0dada8  LAB_0dada8: mov r12,#0x2d
0dadac  mov r6,r1
0dadae  movbz r13,RL1
0dadb0  calls 0x0b6b68
0dadb4  bmov 0xfda2.0xd,0xfd9c.0x1
0dadb8  jmpr cc_UC,0x0dadc2
0dadba  LAB_0dadba: mov r12,#0x2d
0dadbe  calls 0x0b75cc
0dadc2  LAB_0dadc2: jb 0xfd80.0xc,0x0dadd4
0dadc6  movb RL6,0xc812
0dadca  jmpr cc_EQ,0x0dadd0
0dadcc  jb 0xfdbe.0x0,0x0dadd4
0dadd0  LAB_0dadd0: jb 0xfdbe.0x0,0x0dae76
0dadd4  LAB_0dadd4: movb RL6,0xcbeb
0dadd8  jmpa cc_NE,0x0dae72
0daddc  mov r12,0xf968
0dade0  and r12,0xf96c
0dade4  jb r12.0x8,0x0dae76
0dade8  mov r12,0xf96c
0dadec  and r12,0xf970
0dadf0  jb r12.0x8,0x0dae76
0dadf4  mov r12,0xf968
0dadf8  jnb r12.0x8,0x0dae0a
0dadfc  mov r12,#0x33
0dae00  mov r13,#0x1
0dae02  calls 0x0b6b68
0dae06  jmpa cc_UC,0x0dae6c
0dae0a  LAB_0dae0a: mov r6,0xf96c
0dae0e  jb r6.0x8,0x0dae1a
0dae12  mov r6,0xf970
0dae16  jnb r6.0x8,0x0dae34
0dae1a  LAB_0dae1a: jb 0xfdd2.0x4,0x0dae24
0dae1e  bset 0xfd80.0xe
0dae20  bclr 0xfd80.0xf
0dae22  jmpr cc_UC,0x0dae28
0dae24  LAB_0dae24: bset 0xfd80.0xf
0dae26  bclr 0xfd80.0xe
0dae28  LAB_0dae28: mov r12,#0x33
0dae2c  mov r13,#0x3
0dae2e  calls 0x0b6b68
0dae32  jmpr cc_UC,0x0dae6c
0dae34  LAB_0dae34: mov r12,#0x33
0dae38  calls 0x0b7460
0dae3c  movb RL6,RL4
0dae3e  jnb 0xfdd2.0x4,0x0dae4e
0dae42  cmpb RL6,#0x3
0dae44  jmpr cc_NE,0x0dae4a
0dae46  jb 0xfd80.0xf,0x0dae62
0dae4a  LAB_0dae4a: cmpb RL6,#0x1
0dae4c  jmpr cc_EQ,0x0dae62
0dae4e  LAB_0dae4e: jb 0xfdd2.0x4,0x0dae5a
0dae52  cmpb RL6,#0x3
0dae54  jmpr cc_NE,0x0dae5a
0dae56  jb 0xfd80.0xe,0x0dae62
0dae5a  LAB_0dae5a: cmpb RL6,#0x3
0dae5c  jmpr cc_EQ,0x0dae76
0dae5e  cmpb RL6,#0x1
0dae60  jmpr cc_EQ,0x0dae76
0dae62  LAB_0dae62: mov r12,#0x33
0dae66  mov r13,#0x0
0dae68  calls 0x0b6b68
0dae6c  LAB_0dae6c: bmov 0xfda4.0x3,0xfd9c.0x1
0dae70  jmpr cc_UC,0x0dae76
0dae72  LAB_0dae72: addb 0xcbeb,0xff1e
0dae76  LAB_0dae76: jnb 0xfd74.0xb,0x0daebe
0dae7a  jb 0xfd74.0xc,0x0daebe
0dae7e  jnb 0xfd74.0x6,0x0daebe
0dae82  mov r6,0xf968
0dae86  and r6,0xf96c
0dae8a  jb r6.0x2,0x0daec6
0dae8e  mov r6,0xf968
0dae92  jnb r6.0x2,0x0dae9a
0dae96  movb RL1,#0x1
0dae98  jmpr cc_UC,0x0daeac
0dae9a  LAB_0dae9a: mov r6,0xf96c
0dae9e  or r6,0xf970
0daea2  jnb r6.0x2,0x0daeaa
0daea6  movb RL1,#0x3
0daea8  jmpr cc_UC,0x0daeac
0daeaa  LAB_0daeaa: movb RL1,#0x0
0daeac  LAB_0daeac: mov r12,#0x30
0daeb0  mov r6,r1
0daeb2  movbz r13,RL1
0daeb4  calls 0x0b6b68
0daeb8  bmov 0xfda4.0x0,0xfd9c.0x1
0daebc  jmpr cc_UC,0x0daec6
0daebe  LAB_0daebe: mov r12,#0x30
0daec2  calls 0x0b75cc
0daec6  LAB_0daec6: mov r6,[r0+]
0daec8  rets
*/
