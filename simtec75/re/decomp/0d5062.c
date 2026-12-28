// sys_battery_voltage_task @ 0d5062  (270 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 10 ms task: ubatt window 0x70415/7040D -> 0xF616; when 0xFD8A.15 clear sets axis A = 0x70C27
   (v_ubatt, 8 pts) for 0x71E04+0x700A8 -> 0xF6EC (coil dwell), 0x733ED<<3 -> 0xF6C0, 0x71E14 ->
   0xF6F0; calls 0c4c08 (LEAVES ubatt axis A active into 0x71D3C!) and 0b4d7e; low-ubatt debounce 10
   s -> 0xFD5E.1 */

void sys_battery_voltage_task(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  obd_monitor_inhibit();
  if ((c_ubatt_win_lo < v_ubatt) && (v_ubatt < c_ubatt_win_hi)) {
    if (((v_eng_flags2 & 0x10) == 0) && (DAT_00f616 == 0)) {
      DAT_00f616 = (ushort)c_ubatt_window_delay;
    }
  }
  else {
    v_eng_flags2 = v_eng_flags2 & 0xffef;
    DAT_00f616 = 0;
  }
  ign_dwell_factor();
  if ((v_pwr_flags & 0x8000) == 0) {
    lib_axis_set_a_u8(0xc27,0x1c,v_ubatt);
    uVar2 = lib_split1d_u16((short)&m_coil_dwell_data,0x1c);
    v_coil_dwell = lib_add_u16_s16_sat_u16(uVar2,_c_coil_dwell_ofs);
    uVar3 = lib_split1d_u8((short)&m_inj_deadtime,0x1c);
    DAT_00f6c0 = (uVar3 & 0xff) << 3;
  }
  if ((((v_eng_flags & 2) == 0) && ((v_eng_flags & 1) == 0)) || (c_coil_dwell_cold_ect <= v_ect)) {
    v_pwr_flags = v_pwr_flags & 0xfdff;
  }
  else {
    DAT_00f6ee = (ushort)c_coil_multispark_pause;
    v_coil_dwell_cold = lib_split1d_u16((short)&m_coil_dwell_cold_data,0x1c);
    v_pwr_flags = v_pwr_flags | 0x200;
  }
  air_model_10ms_gains();
  io_switch_inputs_debounce();
  if ((((v_eng_flags & 1) == 0) && ((v_idle_revlim_flags & 2) == 0)) && (v_ubatt < c_ubatt_low_trip)
     ) {
    sVar1 = DAT_00e6dc + 1;
    if (DAT_00e6dc + 1 != 1000) goto LAB_0d515e;
    v_idle_revlim_flags = v_idle_revlim_flags | 2;
  }
  else {
    if (((v_idle_revlim_flags & 2) == 0) || (v_ubatt <= c_ubatt_low_recov)) {
      DAT_00e6dc = 0;
      sVar1 = DAT_00e6dc;
      goto LAB_0d515e;
    }
    sVar1 = DAT_00e6dc + 1;
    if (DAT_00e6dc + 1 != 1000) goto LAB_0d515e;
    v_idle_revlim_flags = v_idle_revlim_flags & 0xfffd;
  }
  DAT_00e6dc = DAT_00e6dc + 1;
  idle_vbatt_tmr_cb();
  sVar1 = DAT_00e6dc;
LAB_0d515e:
  DAT_00e6dc = sVar1;
  if (((DAT_00fd78 & 8) == 0) && ((v_pwr_flags & 0x800) != 0)) {
    obd_oil_pressure_diag();
  }
  DAT_00fd78 = DAT_00fd78 & 0xfff7 | ((v_pwr_flags & 0x800) >> 0xb) << 3;
  return;
}


/* ---- disassembly ----
0d5062  calls 0x0b5eae
0d5066  movb RL1,0xcd3a
0d506a  cmpb RL1,0x415
0d506e  jmpr cc_ULE,0x0d508e
0d5070  movb RL1,0xcd3a
0d5074  cmpb RL1,0x40d
0d5078  jmpr cc_NC,0x0d508e
0d507a  jb 0xfdc2.0x4,0x0d5094
0d507e  mov r12,0xf616
0d5082  jmpr cc_NE,0x0d5094
0d5084  movbz r13,0x2ea
0d5088  mov 0xf616,r13
0d508c  jmpr cc_UC,0x0d5094
0d508e  LAB_0d508e: bclr 0xfdc2.0x4
0d5090  mov 0xf616,0xff1c
0d5094  LAB_0d5094: calls 0x0ba0ec
0d5098  jb 0xfd8a.0xf,0x0d50da
0d509c  mov r12,#0xc27
0d50a0  mov r13,#0x1c
0d50a4  movbz r14,0xcd3a
0d50a8  calls 0x0a3002
0d50ac  mov r12,#0x1e04
0d50b0  mov r13,#0x1c
0d50b4  calls 0x0a31a0
0d50b8  mov r12,r4
0d50ba  mov r13,0xa8
0d50be  calls 0x0a42f4
0d50c2  mov 0xf6ec,r4
0d50c6  mov r12,#0x33ed
0d50ca  mov r13,#0x1c
0d50ce  calls 0x0a3168
0d50d2  movbz r12,RL4
0d50d4  shl r12,#0x3
0d50d6  mov 0xf6c0,r12
0d50da  LAB_0d50da: jb 0xfdbe.0x1,0x0d50e2
0d50de  jnb 0xfdbe.0x0,0x0d5108
0d50e2  LAB_0d50e2: movb RL1,0xcb55
0d50e6  cmpb RL1,0x36e
0d50ea  jmpr cc_NC,0x0d5108
0d50ec  movbz r12,0x1d3
0d50f0  mov 0xf6ee,r12
0d50f4  mov r12,#0x1e14
0d50f8  mov r13,#0x1c
0d50fc  calls 0x0a31a0
0d5100  mov 0xf6f0,r4
0d5104  bset 0xfd8a.0x9
0d5106  jmpr cc_UC,0x0d510a
0d5108  LAB_0d5108: bclr 0xfd8a.0x9
0d510a  LAB_0d510a: calls 0x0c4c08
0d510e  calls 0x0b4d7e
0d5112  jb 0xfdbe.0x0,0x0d5136
0d5116  jb 0xfd5e.0x1,0x0d5136
0d511a  movb RL1,0xcd3a
0d511e  cmpb RL1,0x421
0d5122  jmpr cc_NC,0x0d5136
0d5124  sub 0xe6dc,0xff1e
0d5128  mov r12,0xe6dc
0d512c  cmp r12,#0x3e8
0d5130  jmpr cc_NE,0x0d515e
0d5132  bset 0xfd5e.0x1
0d5134  jmpr cc_UC,0x0d5154
0d5136  LAB_0d5136: jnb 0xfd5e.0x1,0x0d515a
0d513a  movb RL1,0xcd3a
0d513e  cmpb RL1,0x420
0d5142  jmpr cc_ULE,0x0d515a
0d5144  sub 0xe6dc,0xff1e
0d5148  mov r12,0xe6dc
0d514c  cmp r12,#0x3e8
0d5150  jmpr cc_NE,0x0d515e
0d5152  bclr 0xfd5e.0x1
0d5154  LAB_0d5154: calls 0x0c850c
0d5158  jmpr cc_UC,0x0d515e
0d515a  LAB_0d515a: mov 0xe6dc,0xff1c
0d515e  LAB_0d515e: jb 0xfd78.0x3,0x0d516a
0d5162  jnb 0xfd8a.0xb,0x0d516a
0d5166  calls 0x0dba2c
0d516a  LAB_0d516a: bmov 0xfd78.0x3,0xfd8a.0xb
0d516e  rets
*/
