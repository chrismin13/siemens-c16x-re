// cam_ex_monitor @ 0b32d2  (154 bytes)

/* Fault check of the exhaust cam sensor (P0365, id 3), same way as the intake one: symptom 3 = no
   edge since the last check (0xFD8E.5), symptom 4 = edge tooth 0xCD42 outside 41..57 or 101..117
   (0x700F0, 0x700F1) while the cam control is off */

void cam_ex_monitor(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar3 = 0;
  if ((v_flt_present_bits & 8) != 0) {
    return;
  }
  if ((v_pwr_flags & 0x800) == 0) {
    return;
  }
  if ((v_crk_flags & 0x20) == 0) {
    return;
  }
  uVar2 = obd_fault_get_entry_ptr(1);
  if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) != '\0') {
    return;
  }
  if ((v_crk_flags2 & 0x20) == 0) {
    uVar3 = 3;
    uVar2 = v_crk_flags2;
  }
  else {
    uVar2 = v_crk_flags2 & 0xffdf;
    if (v_cam_ctrl_state == 0) {
      if ((bool)((byte)((v_crk_flags2 & 0x40) >> 6) ^ (byte)((v_crk_flags2 & 0x80) >> 7))) {
        v_crk_flags2 = uVar2;
        bVar1 = lib_sub_sat_u8(c_cam_ex_mon_edge_b,(char)c_cam_ex_mon_win_lo);
        if ((bVar1 < v_camex_edge_tooth) &&
           (bVar1 = lib_add_sat_u8(c_cam_ex_mon_edge_b,
                                   (char)c_cam_ex_mon_win_lo + (char)c_cam_ex_mon_win_hi),
           uVar2 = v_crk_flags2, v_camex_edge_tooth < bVar1)) goto LAB_0b335c;
      }
      else {
        v_crk_flags2 = uVar2;
        bVar1 = lib_sub_sat_u8(c_cam_ex_mon_edge_a,(char)c_cam_ex_mon_win_lo);
        if ((bVar1 < v_camex_edge_tooth) &&
           (bVar1 = lib_add_sat_u8(c_cam_ex_mon_edge_a,
                                   (char)c_cam_ex_mon_win_lo + (char)c_cam_ex_mon_win_hi),
           uVar2 = v_crk_flags2, v_camex_edge_tooth < bVar1)) goto LAB_0b335c;
      }
      uVar3 = 4;
      uVar2 = v_crk_flags2;
    }
  }
LAB_0b335c:
  v_crk_flags2 = uVar2;
  obd_fault_report_deb(3,uVar3);
  v_flt_present_bits = v_flt_present_bits & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
  return;
}


/* ---- disassembly ----
0b32d2  mov [-r0],r6
0b32d4  movb RL6,#0x0
0b32d6  jb 0xfd9e.0x3,0x0b3368
0b32da  jnb 0xfd8a.0xb,0x0b3368
0b32de  jnb 0xfd8c.0x5,0x0b3368
0b32e2  mov r12,#0x1
0b32e4  calls 0x0b7484
0b32e8  movb RL1,[r4]
0b32ea  jmpa cc_NE,0x0b3368
0b32ee  jnb 0xfd8e.0x5,0x0b335a
0b32f2  bclr 0xfd8e.0x5
0b32f4  mov r12,0xd3ea
0b32f8  jmpr cc_NE,0x0b335c
0b32fa  bcmp 0xfd8e.0x6,0xfd8e.0x7
0b32fe  jmpr cc_NN,0x0b332c
0b3300  movbz r12,0xf1
0b3304  movbz r13,0xed
0b3308  calls 0x0a4e94
0b330c  cmpb RL4,0xcd42
0b3310  jmpr cc_NC,0x0b3356
0b3312  movbz r12,0xf1
0b3316  movb RL1,0xed
0b331a  addb RL1,0xeb
0b331e  movbz r13,RL1
0b3320  calls 0x0a42ce
0b3324  cmpb RL4,0xcd42
0b3328  jmpr cc_UGT,0x0b335c
0b332a  jmpr cc_UC,0x0b3356
0b332c  LAB_0b332c: movbz r12,0xf0
0b3330  movbz r13,0xed
0b3334  calls 0x0a4e94
0b3338  cmpb RL4,0xcd42
0b333c  jmpr cc_NC,0x0b3356
0b333e  movbz r12,0xf0
0b3342  movb RL1,0xed
0b3346  addb RL1,0xeb
0b334a  movbz r13,RL1
0b334c  calls 0x0a42ce
0b3350  cmpb RL4,0xcd42
0b3354  jmpr cc_UGT,0x0b335c
0b3356  LAB_0b3356: movb RL6,#0x4
0b3358  jmpr cc_UC,0x0b335c
0b335a  LAB_0b335a: movb RL6,#0x3
0b335c  LAB_0b335c: mov r12,#0x3
0b335e  movbz r13,RL6
0b3360  calls 0x0b6b68
0b3364  bmov 0xfd9e.0x3,0xfd9c.0x1
0b3368  LAB_0b3368: mov r6,[r0+]
0b336a  rets
*/
