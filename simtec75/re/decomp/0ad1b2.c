// thr_setpoint_select @ 0ad1b2  (84 bytes)

/* Chooses the throttle target 0xD0BE every 5 ms, called from 0acf8e; the first that applies wins:
   drive off = rest angle 0xD0C0; throttle adaptation (0xFD6A.7) = 0xE492; ignition on (0xFD8A.11) =
   0xE4B2, the normal case (0ad1c8); engine running down after key-off (0xFD28.14) = curve 0x720FE
   by rpm (1.0, 3.4, 6.6, 10.5 degrees at 512, 2016, 4000, 6400 rpm); else the rest angle. After
   that 0cfef8 may put in a value from the workshop tool */

void thr_setpoint_select(void)

{
  if ((v_mon_faults_c & 0x40) == 0) {
    if ((v_tps_start_flags & 0x80) != 0) {
      v_thr_setpoint = v_thr_adapt_cmd;
      goto LAB_0ad200;
    }
    if ((v_pwr_flags & 0x800) != 0) {
      v_thr_setpoint = v_thr_setpoint_run;
      goto LAB_0ad200;
    }
    if ((v_mon_faults_c & 0x4000) != 0) {
      lib_axis_set_a_u8(0xbfd,0x1c,v_rpm32);
      v_thr_setpoint = lib_split1d_u16((short)&m_thr_keyoff_curve,0x1c);
      goto LAB_0ad200;
    }
  }
  v_thr_setpoint = v_thr_rest_angle;
LAB_0ad200:
  thr_devctl_check();
  return;
}


/* ---- disassembly ----
0ad1b2  jb 0xfd28.0x6,0x0ad1f8
0ad1b6  jnb 0xfd6a.0x7,0x0ad1c4
0ad1ba  mov r12,0xe492
0ad1be  mov 0xd0be,r12
0ad1c2  jmpr cc_UC,0x0ad200
0ad1c4  LAB_0ad1c4: jnb 0xfd8a.0xb,0x0ad1d2
0ad1c8  mov r12,0xe4b2
0ad1cc  mov 0xd0be,r12
0ad1d0  jmpr cc_UC,0x0ad200
0ad1d2  LAB_0ad1d2: jnb 0xfd28.0xe,0x0ad1f8
0ad1d6  mov r12,#0xbfd
0ad1da  mov r13,#0x1c
0ad1de  movbz r14,0xcada
0ad1e2  calls 0x0a3002
0ad1e6  mov r12,#0x20fe
0ad1ea  mov r13,#0x1c
0ad1ee  calls 0x0a31a0
0ad1f2  mov 0xd0be,r4
0ad1f6  jmpr cc_UC,0x0ad200
0ad1f8  LAB_0ad1f8: mov r12,0xd0c0
0ad1fc  mov 0xd0be,r12
0ad200  LAB_0ad200: calls 0x0cfef8
0ad204  rets
*/
