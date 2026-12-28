// cam_in_monitor @ 0b3198  (246 bytes)

/* Fault check of the intake cam sensor (P0340, id 2) while synchronised and the crank has no error
   count. Symptom 3 = no cam edge since the last check. Symptom 4 = edge at the wrong tooth: while
   the cam control is off (0xD3EA = 0) the edge tooth 0xCD3F must be near 17 or 77 (0x70100,
   0x70101, about 3..21 or 63..81). If the fault shows during a start, it sets 0xFD8A.8 so that both
   coils of a pair fire */

void cam_in_monitor(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar2 = 0;
  if ((v_pwr_flags & 0x800) == 0) {
    return;
  }
  if ((v_crk_flags & 0x20) == 0) {
    return;
  }
  uVar3 = obd_fault_get_entry_ptr(1);
  if (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) != '\0') {
    return;
  }
  if ((v_flt_present_bits & 4) != 0) goto LAB_0b3234;
  if ((v_crk_flags & 0x80) == 0) {
    uVar2 = 3;
  }
  else if (v_cam_ctrl_state == 0) {
    if ((bool)((byte)(v_crk_flags >> 8) & 1 ^ (byte)((v_crk_flags2 & 0x80) >> 7))) {
      bVar1 = lib_sub_sat_u8((undefined1)c_cam_in_mon_edge_b,
                             (char)c_cam_in_mon_win_lo + (char)c_cam_in_mon_win_hi);
      if ((v_camin_edge_tooth <= bVar1) ||
         (bVar1 = lib_add_sat_u8((undefined1)c_cam_in_mon_edge_b,(char)c_cam_in_mon_win_lo),
         bVar1 <= v_camin_edge_tooth)) goto LAB_0b3222;
    }
    else {
      bVar1 = lib_sub_sat_u8(c_cam_in_mon_edge_a,
                             (char)c_cam_in_mon_win_lo + (char)c_cam_in_mon_win_hi);
      if ((v_camin_edge_tooth <= bVar1) ||
         (bVar1 = lib_add_sat_u8(c_cam_in_mon_edge_a,(char)c_cam_in_mon_win_lo),
         bVar1 <= v_camin_edge_tooth)) {
LAB_0b3222:
        uVar2 = 4;
      }
    }
  }
  obd_fault_report_deb(2,uVar2);
  v_flt_present_bits = v_flt_present_bits & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
LAB_0b3234:
  if ((v_cru_flags & 4) == 0) {
    if (DAT_00c7bc != '\0') {
      DAT_00c7bc = DAT_00c7bc + -1;
    }
    uVar3 = obd_fault_get_entry_ptr(2);
    if ((char)(*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) + DAT_00c7bc) == '\0') {
      obd_fault_report(2,0);
      v_flt_present_bits = v_flt_present_bits & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
    }
    else {
      uVar3 = obd_fault_get_entry_ptr(2);
      if (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) !=
          *(char *)((uint3)(USHORT_090ea0 + 3 & 0x3fff) + 0x70000)) {
        return;
      }
      uVar2 = obd_fault_get_symptom(2);
      obd_fault_report(2,uVar2);
      v_flt_present_bits = v_flt_present_bits & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
      v_pwr_flags = v_pwr_flags | 0x100;
      v_crk_flags2 = v_crk_flags2 | 8;
    }
    v_cru_flags = v_cru_flags | 4;
  }
  return;
}


/* ---- disassembly ----
0b3198  mov [-r0],r6
0b319a  movb RL6,#0x0
0b319c  jb 0xfd8a.0xb,0x0b31a4
0b31a0  jmpa cc_UC,0x0b328a
0b31a4  LAB_0b31a4: jb 0xfd8c.0x5,0x0b31ac
0b31a8  jmpa cc_UC,0x0b328a
0b31ac  LAB_0b31ac: mov r12,#0x1
0b31ae  calls 0x0b7484
0b31b2  movb RL1,[r4]
0b31b4  jmpa cc_NE,0x0b328a
0b31b8  jb 0xfd9e.0x2,0x0b3234
0b31bc  jnb 0xfd8c.0x7,0x0b3226
0b31c0  mov r12,0xd3ea
0b31c4  jmpr cc_NE,0x0b3228
0b31c6  bcmp 0xfd8c.0x8,0xfd8e.0x7
0b31ca  jmpr cc_NN,0x0b31f8
0b31cc  movbz r12,0x101
0b31d0  movb RL1,0xfd
0b31d4  addb RL1,0xfb
0b31d8  movbz r13,RL1
0b31da  calls 0x0a4e94
0b31de  cmpb RL4,0xcd3f
0b31e2  jmpr cc_NC,0x0b3222
0b31e4  movbz r12,0x101
0b31e8  movbz r13,0xfd
0b31ec  calls 0x0a42ce
0b31f0  cmpb RL4,0xcd3f
0b31f4  jmpr cc_UGT,0x0b3228
0b31f6  jmpr cc_UC,0x0b3222
0b31f8  LAB_0b31f8: movbz r12,0x100
0b31fc  movb RL1,0xfd
0b3200  addb RL1,0xfb
0b3204  movbz r13,RL1
0b3206  calls 0x0a4e94
0b320a  cmpb RL4,0xcd3f
0b320e  jmpr cc_NC,0x0b3222
0b3210  movbz r12,0x100
0b3214  movbz r13,0xfd
0b3218  calls 0x0a42ce
0b321c  cmpb RL4,0xcd3f
0b3220  jmpr cc_UGT,0x0b3228
0b3222  LAB_0b3222: movb RL6,#0x4
0b3224  jmpr cc_UC,0x0b3228
0b3226  LAB_0b3226: movb RL6,#0x3
0b3228  LAB_0b3228: mov r12,#0x2
0b322a  movbz r13,RL6
0b322c  calls 0x0b6b68
0b3230  bmov 0xfd9e.0x2,0xfd9c.0x1
0b3234  LAB_0b3234: jb 0xfd3c.0x2,0x0b328a
0b3238  movb RL6,0xc7bc
0b323c  jmpr cc_EQ,0x0b3242
0b323e  addb 0xc7bc,0xff1e
0b3242  LAB_0b3242: mov r12,#0x2
0b3244  calls 0x0b7484
0b3248  movb RL6,[r4]
0b324a  addb RL6,0xc7bc
0b324e  jmpr cc_NE,0x0b325e
0b3250  mov r12,#0x2
0b3252  mov r13,#0x0
0b3254  calls 0x0b6f98
0b3258  bmov 0xfd9e.0x2,0xfd9c.0x1
0b325c  jmpr cc_UC,0x0b3288
0b325e  LAB_0b325e: mov r12,#0x2
0b3260  calls 0x0b7484
0b3264  movb RL6,[r4]
0b3266  mov r12,0x8ea0
0b326a  movb RL1,[r12+#0x3]
0b326e  cmpb RL6,RL1
0b3270  jmpr cc_NE,0x0b328a
0b3272  mov r12,#0x2
0b3274  calls 0x0b7460
0b3278  movbz r13,RL4
0b327a  mov r12,#0x2
0b327c  calls 0x0b6f98
0b3280  bmov 0xfd9e.0x2,0xfd9c.0x1
0b3284  bset 0xfd8a.0x8
0b3286  bset 0xfd8e.0x3
0b3288  LAB_0b3288: bset 0xfd3c.0x2
0b328a  LAB_0b328a: mov r6,[r0+]
0b328c  rets
*/
