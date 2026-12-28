// lam_o2_up_swing_diag @ 0c3652  (166 bytes)

/* task 0x07 (1 s): front O2 peak-to-peak amplitude/slow-response check -> id 0x6A (P0130 sym 4/0),
   checks 0xD6C8==4 */

void lam_o2_up_swing_diag(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar2 = 0;
  if ((DAT_00e322 & 0x10) == 0) {
    if (((v_lam_oil_flags & 0x100) == 0) && ((v_lam_oil_flags & 0x400) == 0)) {
      if ((v_lam_cl_flags & 1) == 0) {
        v_lam_o2_up_slow_tmr = 0;
        v_lam_oil_flags = v_lam_oil_flags & 0xfbff;
      }
      else {
        v_lam_o2_up_slow_tmr = v_lam_o2_up_slow_tmr + 1;
        if (c_o2_up_slow_tmr_max < v_lam_o2_up_slow_tmr) {
          v_lam_oil_flags = v_lam_oil_flags | 0x400;
        }
      }
      if (c_o2_up_swing_f484_min <= v_lam_switch_cnt) {
        v_lam_oil_flags = v_lam_oil_flags | 0x100;
      }
    }
    else if (((((DAT_00fdaa & 0x4000) == 0) || (c_o2_up_diag_exhtemp_min < v_exh_temp)) &&
             (v_o2h_front_state == 4)) && ((DAT_00fdaa & 0x200) == 0)) {
      uVar1 = lib_sub_sat_u16(DAT_00f4d2,DAT_00f4d4);
      if ((uVar1 < c_o2_up_swing_min) ||
         (((v_lam_oil_flags & 0x400) != 0 &&
          ((c_o2_up_init_max << 6 == DAT_00f4d2 || (c_o2_up_init_min << 6 == DAT_00f4d4)))))) {
        uVar2 = 4;
      }
      obd_fault_report_deb(0x6a,uVar2);
      DAT_00fdaa = DAT_00fdaa & 0xfbff | ((v_flt_status_tmp & 2) >> 1) << 10;
    }
  }
  else {
    v_lam_o2_up_slow_tmr = 0;
    v_lam_oil_flags = v_lam_oil_flags & 0xfbff;
  }
  return;
}


/* ---- disassembly ----
0c3652  mov [-r0],r6
0c3654  movb RL6,#0x0
0c3656  movb RL1,0xe322
0c365a  jb r1.0x4,0x0c36ee
0c365e  jb 0xfd52.0x8,0x0c3666
0c3662  jnb 0xfd52.0xa,0x0c36c4
0c3666  LAB_0c3666: jnb 0xfdaa.0xe,0x0c3676
0c366a  mov r12,0xe458
0c366e  cmp r12,0x7b6
0c3672  jmpa cc_ULE,0x0c36f4
0c3676  LAB_0c3676: mov r12,0xd6c8
0c367a  cmp r12,#0x4
0c367c  jmpa cc_NE,0x0c36f4
0c3680  jb 0xfdaa.0x9,0x0c36f4
0c3684  mov r12,0xf4d2
0c3688  mov r13,0xf4d4
0c368c  calls 0x0a4eb2
0c3690  cmp r4,0x852
0c3694  jmpr cc_C,0x0c36b2
0c3696  jnb 0xfd52.0xa,0x0c36b4
0c369a  mov r12,0x870
0c369e  shl r12,#0x6
0c36a0  cmp r12,0xf4d2
0c36a4  jmpr cc_EQ,0x0c36b2
0c36a6  mov r12,0x872
0c36aa  shl r12,#0x6
0c36ac  cmp r12,0xf4d4
0c36b0  jmpr cc_NE,0x0c36b4
0c36b2  LAB_0c36b2: movb RL6,#0x4
0c36b4  LAB_0c36b4: mov r12,#0x6a
0c36b8  movbz r13,RL6
0c36ba  calls 0x0b6b68
0c36be  bmov 0xfdaa.0xa,0xfd9c.0x1
0c36c2  jmpr cc_UC,0x0c36f4
0c36c4  LAB_0c36c4: jnb 0xfdb6.0x0,0x0c36da
0c36c8  sub 0xd6b8,0xff1e
0c36cc  mov r6,0xd6b8
0c36d0  cmp r6,0x746
0c36d4  jmpr cc_ULE,0x0c36e0
0c36d6  bset 0xfd52.0xa
0c36d8  jmpr cc_UC,0x0c36e0
0c36da  LAB_0c36da: mov 0xd6b8,0xff1c
0c36de  bclr 0xfd52.0xa
0c36e0  LAB_0c36e0: movb RL6,0xf484
0c36e4  cmpb RL6,0x1ec
0c36e8  jmpr cc_C,0x0c36f4
0c36ea  bset 0xfd52.0x8
0c36ec  jmpr cc_UC,0x0c36f4
0c36ee  LAB_0c36ee: mov 0xd6b8,0xff1c
0c36f2  bclr 0xfd52.0xa
0c36f4  LAB_0c36f4: mov r6,[r0+]
0c36f6  rets
*/
