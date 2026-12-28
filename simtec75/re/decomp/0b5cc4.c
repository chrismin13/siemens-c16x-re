// cool_thst_diag @ 0b5cc4  (206 bytes)

/* called by 0dace2: P0597 (id 0x68) thermostat heater output stage diagnosis from driver status
   0xF968/F96C/F970 bit 14 within duty window [70586, 70582] (4.5..97.5%) and 0xC1B2 rationality
   pass */

void cool_thst_diag(void)

{
  undefined2 uVar1;
  
  uVar1 = 0;
  if (((((v_pwr_flags & 0x800) != 0) && ((v_pwr_flags & 0x4000) != 0)) &&
      (c_thst_diag_duty_min <= v_thst_duty)) &&
     ((v_thst_duty <= c_thst_diag_duty_max && ((v_drv_flags2 & 0x40) == 0)))) {
    if ((DAT_00f968 & 0x4000) == 0) {
      if ((DAT_00f96c & 0x4000) == 0) {
        if ((DAT_00f970 & 0x4000) == 0) {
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
    if (((((DAT_00fdaa & 0x100) == 0) || ((DAT_00f968 & 0x4000) == 0)) &&
        (((DAT_00fdaa & 0x100) == 0 || ((DAT_00f96c & 0x4000) == 0)))) &&
       (((DAT_00fdaa & 0x100) == 0 || ((DAT_00f970 & 0x4000) == 0)))) {
      if ((DAT_00fdaa & 0x100) == 0) {
        v_drv_flags2 = v_drv_flags2 & 0xfeff;
      }
    }
    else {
      v_drv_flags2 = v_drv_flags2 | 0x100;
    }
    DAT_00f968 = DAT_00f968 & 0xbfff;
    DAT_00f96c = DAT_00f96c & 0xbfff;
    DAT_00f970 = DAT_00f970 & 0xbfff;
  }
  if ((((v_pwr_flags & 0x800) != 0) && ((v_pwr_flags & 0x4000) != 0)) &&
     ((v_drv_flags2 & 0x100) == 0)) {
    if (v_thst_stuck_open == '\x01') {
      uVar1 = 4;
    }
    if (((DAT_00fdaa & 0x100) == 0) || (v_thst_stuck_open != '\x01')) {
      if ((DAT_00fdaa & 0x100) == 0) {
        v_drv_flags2 = v_drv_flags2 & 0xffbf;
      }
    }
    else {
      v_drv_flags2 = v_drv_flags2 | 0x40;
    }
  }
  obd_fault_report_deb(0x68,uVar1);
  DAT_00fdaa = DAT_00fdaa & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
  return;
}


/* ---- disassembly ----
0b5cc4  movb RL1,#0x0
0b5cc6  jnb 0xfd8a.0xb,0x0b5d52
0b5cca  jnb 0xfd8a.0xe,0x0b5d52
0b5cce  mov r12,0xd1c0
0b5cd2  cmp r12,0x586
0b5cd6  jmpa cc_C,0x0b5d52
0b5cda  cmp r12,0x582
0b5cde  jmpa cc_UGT,0x0b5d52
0b5ce2  jb 0xfd42.0x6,0x0b5d52
0b5ce6  mov r13,0xf968
0b5cea  jnb r13.0xe,0x0b5cf2
0b5cee  movb RL1,#0x1
0b5cf0  jmpr cc_UC,0x0b5d0c
0b5cf2  LAB_0b5cf2: mov r12,0xf96c
0b5cf6  jnb r12.0xe,0x0b5cfe
0b5cfa  movb RL1,#0x2
0b5cfc  jmpr cc_UC,0x0b5d0c
0b5cfe  LAB_0b5cfe: mov r12,0xf970
0b5d02  jnb r12.0xe,0x0b5d0a
0b5d06  movb RL1,#0x3
0b5d08  jmpr cc_UC,0x0b5d0c
0b5d0a  LAB_0b5d0a: movb RL1,#0x0
0b5d0c  LAB_0b5d0c: jnb 0xfdaa.0x8,0x0b5d18
0b5d10  mov r12,0xf968
0b5d14  jb r12.0xe,0x0b5d30
0b5d18  LAB_0b5d18: jnb 0xfdaa.0x8,0x0b5d24
0b5d1c  mov r12,0xf96c
0b5d20  jb r12.0xe,0x0b5d30
0b5d24  LAB_0b5d24: jnb 0xfdaa.0x8,0x0b5d34
0b5d28  mov r12,0xf970
0b5d2c  jnb r12.0xe,0x0b5d34
0b5d30  LAB_0b5d30: bset 0xfd42.0x8
0b5d32  jmpr cc_UC,0x0b5d3a
0b5d34  LAB_0b5d34: jb 0xfdaa.0x8,0x0b5d3a
0b5d38  bclr 0xfd42.0x8
0b5d3a  LAB_0b5d3a: mov r12,#0xbfff
0b5d3e  and 0xf968,r12
0b5d42  mov r12,#0xbfff
0b5d46  and 0xf96c,r12
0b5d4a  mov r12,#0xbfff
0b5d4e  and 0xf970,r12
0b5d52  LAB_0b5d52: jnb 0xfd8a.0xb,0x0b5d7e
0b5d56  jnb 0xfd8a.0xe,0x0b5d7e
0b5d5a  jb 0xfd42.0x8,0x0b5d7e
0b5d5e  movb RL2,0xc1b2
0b5d62  cmpb RL2,#0x1
0b5d64  jmpr cc_NE,0x0b5d68
0b5d66  movb RL1,#0x4
0b5d68  LAB_0b5d68: jnb 0xfdaa.0x8,0x0b5d74
0b5d6c  movb RL2,0xc1b2
0b5d70  cmpb RL2,#0x1
0b5d72  jmpr cc_EQ,0x0b5d7c
0b5d74  LAB_0b5d74: jb 0xfdaa.0x8,0x0b5d7e
0b5d78  bclr 0xfd42.0x6
0b5d7a  jmpr cc_UC,0x0b5d7e
0b5d7c  LAB_0b5d7c: bset 0xfd42.0x6
0b5d7e  LAB_0b5d7e: mov [-r0],r1
0b5d80  mov r12,#0x68
0b5d84  mov r1,[r0+]
0b5d86  movbz r13,RL1
0b5d88  calls 0x0b6b68
0b5d8c  bmov 0xfdaa.0x8,0xfd9c.0x1
0b5d90  rets
*/
