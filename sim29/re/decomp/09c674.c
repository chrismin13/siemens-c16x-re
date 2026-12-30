// tq_cold_drag_win_task @ 09c674  (80 bytes)

/* Task 0x3F (100 ms Q2): enables sub-zero cold-driveline torque reserve window 0xFD14.5 while
   time_since_start 0xC92A in [91036..9103e](0xE02F <= 0 C); latches 0xFD14.6 & stops timer once
   elapsed */

void tq_cold_drag_win_task(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar2 = v_amb_temp;
  uVar4 = lib_map1d_u16_x8(0x503e,uVar2);
  uVar1 = v_eng_run_time_100ms;
  uVar5 = v_eng_run_time_100ms;
  if (uVar4 == uVar5 || uVar4 < uVar1) {
    uVar1 = v_tq_revlim_ac_flags;
    v_tq_revlim_ac_flags = uVar1 & 0xffdf;
    uVar1 = v_tq_revlim_ac_flags;
    v_tq_revlim_ac_flags = uVar1 | 0x40;
    DAT_00f82a = 0;
  }
  else {
    uVar2 = v_amb_temp;
    uVar5 = lib_map1d_u16_x8(0x5036,uVar2);
    uVar1 = v_eng_run_time_100ms;
    if (((uVar5 < uVar1) && (uVar1 = v_eng_state_flags, (uVar1 & 0x400) == 0)) &&
       (uVar1 = v_can_cat_flags_fd24, (uVar1 & 0x1000) == 0)) {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    uVar3 = v_tq_revlim_ac_flags;
    uVar5 = PSW;
    uVar1 = v_tq_revlim_ac_flags;
    v_tq_revlim_ac_flags = uVar1 & 0xffdf | ((uVar5 & 0x40) >> 6) << 5;
  }
  return;
}


/* ---- disassembly ----
09c674  mov [-r0],r9
09c676  mov r12,#0x503e
09c67a  movbz r13,0xe02f
09c67e  calls 0x09808a
09c682  mov r9,r4
09c684  cmp r9,0xc92a
09c688  jmpr cc_UGT,0x09c694
09c68a  bclr 0xfd14.0x5
09c68c  bset 0xfd14.0x6
09c68e  mov 0xf82a,0xff1c
09c692  jmpr cc_UC,0x09c6c0
09c694  LAB_09c694: mov r12,#0x5036
09c698  movbz r13,0xe02f
09c69c  calls 0x09808a
09c6a0  mov r9,r4
09c6a2  cmp r9,0xc92a
09c6a6  jmpr cc_NC,0x09c6ba
09c6a8  jmpr cc_UC,0x09c6aa
09c6aa  LAB_09c6aa: jb 0xfd30.0xa,0x09c6ba
09c6ae  jmpr cc_UC,0x09c6b0
09c6b0  LAB_09c6b0: jnb 0xfd24.0xc,0x09c6b6
09c6b4  jmpr cc_UC,0x09c6ba
09c6b6  LAB_09c6b6: bset 0xff10.0x6
09c6b8  jmpr cc_UC,0x09c6bc
09c6ba  LAB_09c6ba: bclr 0xff10.0x6
09c6bc  LAB_09c6bc: bmov 0xfd14.0x5,0xff10.0x6
09c6c0  LAB_09c6c0: mov r9,[r0+]
09c6c2  rets
*/
