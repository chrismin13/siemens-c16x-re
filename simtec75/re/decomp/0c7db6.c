// idle_runup_init @ 0c7db6  (74 bytes)

/* engine-stop init (0d978e): sets v_runup_rpm32 from map 0x91F72(coolant) or limp 0x7029D, seeds
   0xE186 = 0xE190*4, timer 0xF5F8 = 0x70331, clears ambient floors 0xE178/E17A */

void idle_runup_init(void)

{
  if ((v_crk_flags2 & 4) == 0) {
    v_runup_rpm32 = lib_map1d_u8_x8(0x9f72,v_ect);
  }
  else {
    v_runup_rpm32 = c_runup_rpm32_camflt;
  }
  v_runup_rpm_margin = (ushort)v_runup_rpm32 << 5;
  v_idle_target = 0;
  v_idle_target_x4 = DAT_00e190 << 2;
  DAT_00f5f8 = (ushort)c_idle_overshoot_tmr;
  v_idle_floor_cold_amb = 0;
  v_idle_floor_hot_ac = 0;
  v_idle_revlim_flags = v_idle_revlim_flags & 0xfffb;
  return;
}


/* ---- disassembly ----
0c7db6  jnb 0xfd8e.0x2,0x0c7dc4
0c7dba  movb RL1,0x29d
0c7dbe  movb 0xcb4d,RL1
0c7dc2  jmpr cc_UC,0x0c7dd4
0c7dc4  LAB_0c7dc4: mov r12,#0x9f72
0c7dc8  movbz r13,0xcb55
0c7dcc  calls 0x0a349a
0c7dd0  movb 0xcb4d,RL4
0c7dd4  LAB_0c7dd4: movbz r12,0xcb4d
0c7dd8  shl r12,#0x5
0c7dda  mov 0xe174,r12
0c7dde  mov 0xe16a,0xff1c
0c7de2  mov r13,0xe190
0c7de6  shl r13,#0x2
0c7de8  mov 0xe186,r13
0c7dec  movbz r14,0x331
0c7df0  mov 0xf5f8,r14
0c7df4  mov 0xe178,0xff1c
0c7df8  mov 0xe17a,0xff1c
0c7dfc  bclr 0xfd5e.0x2
0c7dfe  rets
*/
