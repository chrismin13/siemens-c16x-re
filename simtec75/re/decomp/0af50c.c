// drv_brake_booster_prep @ 0af50c  (166 bytes)

/* Start values for the brake-booster vacuum model, once at power-up (from 0dcd76): pressure in the
   booster 0xD10E by cal 0x702C9 = 1: the manifold pressure (0xD702, or the raw sensor 0xE0DA); 0 =
   fixed cal 0x70518; 2 = outside pressure 0xD706; other = last drive's 0xD110 + cal 0x704FC. Limit
   0xD11C = 0x7FFF, and the brake state 0xC756 from the switches */

void drv_brake_booster_prep(void)

{
  bool bVar1;
  
  DAT_00d11c = 0x7fff;
  air_pulsation_detect();
  if ((((((v_air_flags & 0x10) == 0) && ((v_eng_flags & 1) == 0)) && ((v_air_flags & 8) == 0)) &&
      (c_air_maf_en != '\0')) || (((v_air_sens_flags & 0x400) != 0 || (c_air_map_en == '\0')))) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  DAT_00d11e = v_veh_accel;
  if ((v_drv_flags & 0x100) == 0) {
    v_brake_event_state = 0;
  }
  else if ((v_drv_flags & 0x200) == 0) {
    v_brake_event_state = 1;
  }
  else {
    v_brake_event_state = 2;
  }
  if (c_brake_booster_p_src == '\0') {
    v_booster_p = c_brake_booster_p_fixed;
    return;
  }
  if (c_brake_booster_p_src == '\x01') {
    if (!bVar1) {
      v_booster_p = v_air_p_man;
      return;
    }
    v_booster_p = v_map_pres;
    return;
  }
  if (c_brake_booster_p_src == '\x02') {
    v_booster_p = v_air_p_amb;
    return;
  }
  v_booster_p = lib_add_sat_u16(v_booster_p_event,c_booster_p_offset);
  return;
}


/* ---- disassembly ----
0af50c  mov r12,#0x7fff
0af510  mov 0xd11c,r12
0af514  calls 0x0c47fa
0af518  jb 0xfd54.0x4,0x0af52a
0af51c  jb 0xfdbe.0x0,0x0af52a
0af520  jb 0xfd54.0x3,0x0af52a
0af524  movb RL1,0x4a5
0af528  jmpr cc_NE,0x0af538
0af52a  LAB_0af52a: jb 0xfd56.0xa,0x0af538
0af52e  movb RL1,0x4a7
0af532  jmpr cc_EQ,0x0af538
0af534  movb RL1,#0x1
0af536  jmpr cc_UC,0x0af53a
0af538  LAB_0af538: movb RL1,#0x0
0af53a  LAB_0af53a: mov r12,0xd180
0af53e  mov 0xd11e,r12
0af542  jb 0xfd40.0x8,0x0af54c
0af546  movb 0xc756,0xff1c
0af54a  jmpr cc_UC,0x0af55e
0af54c  LAB_0af54c: jb 0xfd40.0x9,0x0af558
0af550  movb RL2,#0x1
0af552  movb 0xc756,RL2
0af556  jmpr cc_UC,0x0af55e
0af558  LAB_0af558: movb RL2,#0x2
0af55a  movb 0xc756,RL2
0af55e  LAB_0af55e: movb RL2,0x2c9
0af562  jmpr cc_NE,0x0af56e
0af564  mov r12,0x518
0af568  mov 0xd10e,r12
0af56c  rets
0af56e  LAB_0af56e: movb RL2,0x2c9
0af572  cmpb RL2,#0x1
0af574  jmpr cc_NE,0x0af58e
0af576  cmpb RL1,#0x0
0af578  jmpr cc_NE,0x0af584
0af57a  mov r12,0xd702
0af57e  mov 0xd10e,r12
0af582  rets
0af584  LAB_0af584: mov r12,0xe0da
0af588  mov 0xd10e,r12
0af58c  rets
0af58e  LAB_0af58e: movb RL1,0x2c9
0af592  cmpb RL1,#0x2
0af594  jmpr cc_NE,0x0af5a0
0af596  mov r12,0xd706
0af59a  mov 0xd10e,r12
0af59e  rets
0af5a0  LAB_0af5a0: mov r12,0xd110
0af5a4  mov r13,0x4fc
0af5a8  calls 0x0a42e6
0af5ac  mov 0xd10e,r4
0af5b0  rets
*/
