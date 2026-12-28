// obd_fuel_level_diag @ 0db852  (474 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* task 0x2E (100 ms): P0460 (0x12) CAN mode (0x7048B=1) or analog sensor plausibility */

void obd_fuel_level_diag(void)

{
  char cVar1;
  
  if ((DAT_00fda0 & 0x20) != 0) {
    return;
  }
  if ((v_pwr_flags & 0x800) == 0) {
    return;
  }
  if (c_fuel_lvl_can_en == '\0') {
    cVar1 = obd_fault_get_symptom(0x12);
    if (c_fuel_lvl_hi_thr < v_fuel_level_raw2) {
      if (((DAT_00fda0 & 4) != 0) && (cVar1 == '\x01')) {
        DAT_00cc13 = 0;
        return;
      }
      if (DAT_00cc13 < c_fuel_lvl_deb) {
        DAT_00cc13 = DAT_00cc13 + 1;
        return;
      }
      DAT_00cc13 = 0;
      obd_fault_report(0x12,1);
    }
    else {
      if (((DAT_00fda0 & 4) == 0) || (cVar1 != '\x01')) {
        DAT_00cc13 = 0;
      }
      else if (DAT_00cc13 < c_fuel_lvl_deb) {
        DAT_00cc13 = DAT_00cc13 + 1;
      }
      else {
        DAT_00cc13 = 0;
        obd_fault_report(0x12,0);
        DAT_00fda0 = DAT_00fda0 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
      }
      if (c_fuel_lvl_lo_thr <= v_fuel_level_raw2) {
        if (((DAT_00fda0 & 4) == 0) || (cVar1 != '\x02')) {
          DAT_00cc12 = 0;
        }
        else if (DAT_00cc12 < c_fuel_lvl_deb) {
          DAT_00cc12 = DAT_00cc12 + 1;
        }
        else {
          DAT_00cc12 = 0;
          obd_fault_report(0x12,0);
          DAT_00fda0 = DAT_00fda0 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
        }
        if ((((((v_eng_flags & 8) == 0) && ((v_eng_flags & 0x10) == 0)) &&
             ((v_eng_flags & 0x20) == 0)) ||
            ((v_vehicle_speed <= c_fuel_lvl_spd_min || (_v_fuel_level_f < c_fuel_lvl_f_lo)))) ||
           (c_fuel_lvl_f_hi < _v_fuel_level_f)) {
          DAT_00fd82 = DAT_00fd82 & 0xfbff;
        }
        else {
          if ((DAT_00fd82 & 0x400) != 0) {
            if (c_fuel_lvl_plaus_deb <= DAT_00cc14) {
              obd_fault_report_deb(0x12,4);
              DAT_00fd82 = DAT_00fd82 & 0xfbff;
              DAT_00fda0 = DAT_00fda0 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
              return;
            }
            if ((DAT_00fd46 & 0x8000) == 0) {
              DAT_00cc14 = DAT_00cc14 + 1;
              return;
            }
            DAT_00fd82 = DAT_00fd82 & 0xfbff;
            obd_fault_report_deb(0x12,0);
            goto LAB_0db9f0;
          }
          if (((DAT_00fd76 & 0x800) != 0) && (DAT_00cc14 == 0)) {
            DAT_00fd82 = DAT_00fd82 | 0x400;
            return;
          }
          if ((DAT_00fd76 & 0x800) != 0) {
            return;
          }
        }
        DAT_00cc14 = 0;
        return;
      }
      if (((DAT_00fda0 & 4) != 0) && (cVar1 == '\x02')) {
        DAT_00cc12 = 0;
        return;
      }
      if (DAT_00cc12 < c_fuel_lvl_deb) {
        DAT_00cc12 = DAT_00cc12 + 1;
        return;
      }
      DAT_00cc12 = 0;
      obd_fault_report(0x12,2);
    }
  }
  else {
    if ((v_can_flags & 0x2000) == 0) {
      return;
    }
    if (((DAT_00fd34 & 0x10) == 0) && ((DAT_00fd32 & 0x1000) != 0)) {
      if (DAT_00cc16 == 0) {
        DAT_00fd82 = DAT_00fd82 & 0xfdff;
      }
      else {
        DAT_00cc16 = DAT_00cc16 - 1;
      }
    }
    else if (DAT_00cc16 < c_fuel_lvl_can_deb) {
      DAT_00cc16 = DAT_00cc16 + 1;
    }
    else {
      DAT_00fd82 = DAT_00fd82 | 0x200;
    }
    if ((((DAT_00fd82 & 0x200) == 0) && ((v_flt_active_50 & 0x20) == 0)) &&
       ((v_flt_active_50 & 4) == 0)) {
      obd_fault_report(0x12,0);
    }
    else {
      obd_fault_report(0x12,5);
    }
  }
LAB_0db9f0:
  DAT_00fda0 = DAT_00fda0 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
  return;
}


/* ---- disassembly ----
0db852  mov [-r0],r6
0db854  jnb 0xfda0.0x5,0x0db85c
0db858  jmpa cc_UC,0x0dba28
0db85c  LAB_0db85c: jb 0xfd8a.0xb,0x0db864
0db860  jmpa cc_UC,0x0dba28
0db864  LAB_0db864: movb RL1,0x48b
0db868  jmpr cc_EQ,0x0db8c4
0db86a  jb 0xfd36.0xd,0x0db872
0db86e  jmpa cc_UC,0x0dba28
0db872  LAB_0db872: jb 0xfd34.0x4,0x0db87a
0db876  jb 0xfd32.0xc,0x0db88e
0db87a  LAB_0db87a: movb RL6,0xcc16
0db87e  cmpb RL6,0xc8
0db882  jmpr cc_NC,0x0db88a
0db884  subb 0xcc16,0xff1e
0db888  jmpr cc_UC,0x0db89c
0db88a  LAB_0db88a: bset 0xfd82.0x9
0db88c  jmpr cc_UC,0x0db89c
0db88e  LAB_0db88e: movb RL6,0xcc16
0db892  jmpr cc_NE,0x0db898
0db894  bclr 0xfd82.0x9
0db896  jmpr cc_UC,0x0db89c
0db898  LAB_0db898: addb 0xcc16,0xff1e
0db89c  LAB_0db89c: jb 0xfd82.0x9,0x0db8a8
0db8a0  jb 0xfda8.0x5,0x0db8a8
0db8a4  jnb 0xfda8.0x2,0x0db8b6
0db8a8  LAB_0db8a8: mov r12,#0x12
0db8ac  mov r13,#0x5
0db8ae  calls 0x0b6f98
0db8b2  jmpa cc_UC,0x0db9f0
0db8b6  LAB_0db8b6: mov r12,#0x12
0db8ba  mov r13,#0x0
0db8bc  calls 0x0b6f98
0db8c0  jmpa cc_UC,0x0db9f0
0db8c4  LAB_0db8c4: mov r12,#0x12
0db8c8  calls 0x0b7460
0db8cc  movb RL6,RL4
0db8ce  mov r12,0xd33a
0db8d2  cmp r12,0x818
0db8d6  jmpr cc_ULE,0x0db90c
0db8d8  jnb 0xfda0.0x2,0x0db8e0
0db8dc  cmpb RL6,#0x1
0db8de  jmpr cc_EQ,0x0db904
0db8e0  LAB_0db8e0: movb RL6,0xcc13
0db8e4  cmpb RL6,0x30d
0db8e8  jmpr cc_NC,0x0db8f2
0db8ea  subb 0xcc13,0xff1e
0db8ee  jmpa cc_UC,0x0dba28
0db8f2  LAB_0db8f2: movb 0xcc13,0xff1c
0db8f6  mov r12,#0x12
0db8fa  mov r13,#0x1
0db8fc  calls 0x0b6f98
0db900  jmpa cc_UC,0x0db9f0
0db904  LAB_0db904: movb 0xcc13,0xff1c
0db908  jmpa cc_UC,0x0dba28
0db90c  LAB_0db90c: jnb 0xfda0.0x2,0x0db938
0db910  cmpb RL6,#0x1
0db912  jmpr cc_NE,0x0db938
0db914  movb RL1,0xcc13
0db918  cmpb RL1,0x30d
0db91c  jmpr cc_NC,0x0db924
0db91e  subb 0xcc13,0xff1e
0db922  jmpr cc_UC,0x0db93c
0db924  LAB_0db924: movb 0xcc13,0xff1c
0db928  mov r12,#0x12
0db92c  mov r13,#0x0
0db92e  calls 0x0b6f98
0db932  bmov 0xfda0.0x2,0xfd9c.0x1
0db936  jmpr cc_UC,0x0db93c
0db938  LAB_0db938: movb 0xcc13,0xff1c
0db93c  LAB_0db93c: mov r12,0xd33a
0db940  cmp r12,0x81a
0db944  jmpr cc_NC,0x0db97a
0db946  jnb 0xfda0.0x2,0x0db94e
0db94a  cmpb RL6,#0x2
0db94c  jmpr cc_EQ,0x0db972
0db94e  LAB_0db94e: movb RL6,0xcc12
0db952  cmpb RL6,0x30d
0db956  jmpr cc_NC,0x0db960
0db958  subb 0xcc12,0xff1e
0db95c  jmpa cc_UC,0x0dba28
0db960  LAB_0db960: movb 0xcc12,0xff1c
0db964  mov r12,#0x12
0db968  mov r13,#0x2
0db96a  calls 0x0b6f98
0db96e  jmpa cc_UC,0x0db9f0
0db972  LAB_0db972: movb 0xcc12,0xff1c
0db976  jmpa cc_UC,0x0dba28
0db97a  LAB_0db97a: jnb 0xfda0.0x2,0x0db9a6
0db97e  cmpb RL6,#0x2
0db980  jmpr cc_NE,0x0db9a6
0db982  movb RL6,0xcc12
0db986  cmpb RL6,0x30d
0db98a  jmpr cc_NC,0x0db992
0db98c  subb 0xcc12,0xff1e
0db990  jmpr cc_UC,0x0db9aa
0db992  LAB_0db992: movb 0xcc12,0xff1c
0db996  mov r12,#0x12
0db99a  mov r13,#0x0
0db99c  calls 0x0b6f98
0db9a0  bmov 0xfda0.0x2,0xfd9c.0x1
0db9a4  jmpr cc_UC,0x0db9aa
0db9a6  LAB_0db9a6: movb 0xcc12,0xff1c
0db9aa  LAB_0db9aa: jb 0xfdbe.0x3,0x0db9b6
0db9ae  jb 0xfdbe.0x4,0x0db9b6
0db9b2  jnb 0xfdbe.0x5,0x0dba22
0db9b6  LAB_0db9b6: movb RL6,0xcbc6
0db9ba  cmpb RL6,0x434
0db9be  jmpa cc_ULE,0x0dba22
0db9c2  mov r12,0xd340
0db9c6  cmp r12,0x5d8
0db9ca  jmpr cc_C,0x0dba22
0db9cc  cmp r12,0x5d2
0db9d0  jmpr cc_UGT,0x0dba22
0db9d2  jnb 0xfd82.0xa,0x0dba0e
0db9d6  movb RL1,0xcc14
0db9da  cmpb RL1,0x30c
0db9de  jmpr cc_NC,0x0db9fc
0db9e0  jnb 0xfd46.0xf,0x0db9f6
0db9e4  bclr 0xfd82.0xa
0db9e6  mov r12,#0x12
0db9ea  mov r13,#0x0
0db9ec  calls 0x0b6b68
0db9f0  LAB_0db9f0: bmov 0xfda0.0x2,0xfd9c.0x1
0db9f4  jmpr cc_UC,0x0dba28
0db9f6  LAB_0db9f6: subb 0xcc14,0xff1e
0db9fa  jmpr cc_UC,0x0dba28
0db9fc  LAB_0db9fc: mov r12,#0x12
0dba00  mov r13,#0x4
0dba02  calls 0x0b6b68
0dba06  bmov 0xfda0.0x2,0xfd9c.0x1
0dba0a  bclr 0xfd82.0xa
0dba0c  jmpr cc_UC,0x0dba28
0dba0e  LAB_0dba0e: jnb 0xfd76.0xb,0x0dba1c
0dba12  movb RL6,0xcc14
0dba16  jmpr cc_NE,0x0dba1c
0dba18  bset 0xfd82.0xa
0dba1a  jmpr cc_UC,0x0dba28
0dba1c  LAB_0dba1c: jb 0xfd76.0xb,0x0dba28
0dba20  jmpr cc_UC,0x0dba24
0dba22  LAB_0dba22: bclr 0xfd82.0xa
0dba24  LAB_0dba24: movb 0xcc14,0xff1c
0dba28  LAB_0dba28: mov r6,[r0+]
0dba2a  rets
*/
