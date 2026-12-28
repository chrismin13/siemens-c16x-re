// cru_task @ 0b338e  (262 bytes)

/* task 0x2A (10 ms): calls cru_speed_filter every pass; if configured (FD74.8) runs
   cancel/deviation/status/switch every pass, command priority (cancel 1 > suspend 2 > switch
   0xC7DC), updates 0xC7C0 (DPID 2021); every 10th pass (100 ms) computes 0xD180 accel and runs
   state_machine/setpoint_ramp/speed_controller (also immediately on cancel command 1 while active)
    */

void cru_task(void)

{
  cru_speed_filter();
  if ((DAT_00fd74 & 0x100) == 0) {
    obd_dtc_clear(0xe);
    obd_dtc_clear(0xf);
    obd_dtc_clear(0x10);
    obd_dtc_clear(0x11);
  }
  else {
    cru_cancel_conditions();
    cru_deviation_cancel();
    cru_status_devctl();
    cru_switch_decode();
    if ((v_cru_flags & 0x100) == 0) {
      if ((v_cru_flags & 0x200) == 0) {
        if (((v_cru_switch_cmd == '\x01') || (v_cru_cmd == '\0')) || (v_cru_div == '\t')) {
          v_cru_cmd = v_cru_switch_cmd;
        }
      }
      else {
        v_cru_cmd = '\x02';
      }
    }
    else {
      v_cru_cmd = '\x01';
    }
    if ((v_cru_flags & 0x4000) != 0) {
      if ((v_cru_flags & 0x20) == 0) {
        v_cru_cancel_reason = v_cru_cancel_reason & 3;
      }
      v_cru_cancel_status = v_cru_cancel_reason;
    }
    v_cru_flags = v_cru_flags & 0xffdf | ((v_cru_flags & 0x4000) >> 0xe) << 5;
    if ((v_cru_cmd == '\x01') || (v_cru_cmd == '\x02')) {
      v_cru_cancel_status = v_cru_cancel_status & 0xfd;
    }
    else {
      v_cru_cancel_status = v_cru_cancel_status | 2;
    }
  }
  if (v_cru_div == '\0') {
    v_veh_accel = lib_sub_u16_sat_s16(v_veh_speed_f,v_veh_speed_prev);
    v_veh_speed_prev = v_veh_speed_f;
    if ((DAT_00fd74 & 0x100) != 0) {
      cru_state_machine();
      cru_setpoint_ramp();
      cru_speed_controller();
      v_cru_div = '\t';
      if (v_cru_start_delay != '\0') {
        v_cru_start_delay = v_cru_start_delay + -1;
        return;
      }
    }
  }
  else {
    v_cru_div = v_cru_div + -1;
    if ((((DAT_00fd74 & 0x100) != 0) && (v_cru_cmd == '\x01')) && ((v_cru_flags & 0x4000) != 0)) {
      cru_state_machine();
      cru_setpoint_ramp();
      cru_speed_controller();
    }
  }
  return;
}


/* ---- disassembly ----
0b338e  calls 0x0b4c10
0b3392  jnb 0xfd74.0x8,0x0b3416
0b3396  calls 0x0b35d2
0b339a  calls 0x0b379c
0b339e  calls 0x0b3926
0b33a2  calls 0x0b4600
0b33a6  jnb 0xfd3c.0x8,0x0b33b2
0b33aa  movb RL1,#0x1
0b33ac  movb 0xc7bd,RL1
0b33b0  jmpr cc_UC,0x0b33de
0b33b2  LAB_0b33b2: jnb 0xfd3c.0x9,0x0b33be
0b33b6  movb RL1,#0x2
0b33b8  movb 0xc7bd,RL1
0b33bc  jmpr cc_UC,0x0b33de
0b33be  LAB_0b33be: movb RL1,0xc7dc
0b33c2  cmpb RL1,#0x1
0b33c4  jmpr cc_EQ,0x0b33d6
0b33c6  movb RL2,0xc7bd
0b33ca  jmpr cc_EQ,0x0b33d6
0b33cc  movb RL3,0xc7bf
0b33d0  cmpb RL3,#0x9
0b33d4  jmpr cc_NE,0x0b33de
0b33d6  LAB_0b33d6: movb RL1,0xc7dc
0b33da  movb 0xc7bd,RL1
0b33de  LAB_0b33de: jnb 0xfd3c.0xe,0x0b33f4
0b33e2  jb 0xfd3c.0x5,0x0b33ec
0b33e6  movb RL1,#0x3
0b33e8  andb 0xc7c2,RL1
0b33ec  LAB_0b33ec: movb RL1,0xc7c2
0b33f0  movb 0xc7c0,RL1
0b33f4  LAB_0b33f4: bmov 0xfd3c.0x5,0xfd3c.0xe
0b33f8  movb RL1,0xc7bd
0b33fc  cmpb RL1,#0x1
0b33fe  jmpr cc_EQ,0x0b3404
0b3400  cmpb RL1,#0x2
0b3402  jmpr cc_NE,0x0b340e
0b3404  LAB_0b3404: movb RL1,#0xfd
0b3408  andb 0xc7c0,RL1
0b340c  jmpr cc_UC,0x0b3432
0b340e  LAB_0b340e: movb RL1,#0x2
0b3410  orb 0xc7c0,RL1
0b3414  jmpr cc_UC,0x0b3432
0b3416  LAB_0b3416: mov r12,#0xe
0b3418  calls 0x0b75cc
0b341c  mov r12,#0xf
0b341e  calls 0x0b75cc
0b3422  mov r12,#0x10
0b3426  calls 0x0b75cc
0b342a  mov r12,#0x11
0b342e  calls 0x0b75cc
0b3432  LAB_0b3432: movb RL1,0xc7bf
0b3436  jmpr cc_NE,0x0b3472
0b3438  mov r12,0xd1ac
0b343c  mov r13,0xd182
0b3440  calls 0x0a4e66
0b3444  mov 0xd180,r4
0b3448  mov r12,0xd1ac
0b344c  mov 0xd182,r12
0b3450  jnb 0xfd74.0x8,0x0b3492
0b3454  calls 0x0b3ed2
0b3458  calls 0x0b4126
0b345c  calls 0x0b39dc
0b3460  movb RL1,#0x9
0b3462  movb 0xc7bf,RL1
0b3466  movb RL2,0xc7be
0b346a  jmpr cc_EQ,0x0b3492
0b346c  addb 0xc7be,0xff1e
0b3470  rets
0b3472  LAB_0b3472: addb 0xc7bf,0xff1e
0b3476  jnb 0xfd74.0x8,0x0b3492
0b347a  movb RL1,0xc7bd
0b347e  cmpb RL1,#0x1
0b3480  jmpr cc_NE,0x0b3492
0b3482  jnb 0xfd3c.0xe,0x0b3492
0b3486  calls 0x0b3ed2
0b348a  calls 0x0b4126
0b348e  calls 0x0b39dc
0b3492  LAB_0b3492: rets
*/
