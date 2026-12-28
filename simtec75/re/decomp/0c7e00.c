// idle_overshoot_state @ 0c7e00  (126 bytes)

/* task 0x1E (100 ms via timer 4 0c7e7e): classifies idle approach/overshoot state 0xCAE4 (1=falling
   above target, 2=crossed below, 3=settled/rising within +0x70670) for 0c8390 */

void idle_overshoot_state(void)

{
  if ((0x9c4 < v_rpm) && ((v_idle_cl_flags & 4) == 0)) {
    v_idle_revlim_flags = v_idle_revlim_flags & 0xfff7;
    v_idle_ovr_state = 3;
    return;
  }
  if ((v_eng_flags & 4) == 0) {
    v_idle_revlim_flags = v_idle_revlim_flags & 0xfff7;
  }
  else if ((v_idle_revlim_flags & 8) == 0) {
    v_idle_revlim_flags = v_idle_revlim_flags | 8;
    if (-1 < (short)(v_idle_target - v_rpm)) {
      v_idle_ovr_state = 3;
      v_idle_ovr_rpm_prev = v_rpm;
      return;
    }
  }
  else {
    if (-1 < (short)(v_idle_target - v_rpm)) {
      if (v_idle_ovr_state != '\x03') {
        v_idle_ovr_state = 2;
        v_idle_ovr_rpm_prev = v_rpm;
        return;
      }
      v_idle_ovr_rpm_prev = v_rpm;
      return;
    }
    if (v_idle_ovr_rpm_prev <= v_rpm) {
      v_idle_ovr_state = 3;
      v_idle_ovr_rpm_prev = v_rpm;
      return;
    }
    if ((v_idle_ovr_state == '\x03') && (v_rpm <= (ushort)(v_idle_target + c_idle_overshoot_band)))
    {
      v_idle_ovr_state = 3;
      v_idle_ovr_rpm_prev = v_rpm;
      return;
    }
  }
  v_idle_ovr_state = 1;
  v_idle_ovr_rpm_prev = v_rpm;
  return;
}


/* ---- disassembly ----
0c7e00  mov r12,0xe15a
0c7e04  cmp r12,#0x9c4
0c7e08  jmpr cc_ULE,0x0c7e0e
0c7e0a  jnb 0xfd4e.0x2,0x0c7e74
0c7e0e  LAB_0c7e0e: mov r12,0xe16a
0c7e12  sub r12,0xe15a
0c7e16  jnb 0xfdbe.0x2,0x0c7e62
0c7e1a  jnb 0xfd5e.0x3,0x0c7e54
0c7e1e  cmp r12,#0x0
0c7e20  jmpr cc_SLT,0x0c7e32
0c7e22  movb RL1,0xcae4
0c7e26  cmpb RL1,#0x3
0c7e28  jmpr cc_EQ,0x0c7e6a
0c7e2a  movb RL2,#0x2
0c7e2c  movb 0xcae4,RL2
0c7e30  jmpr cc_UC,0x0c7e6a
0c7e32  LAB_0c7e32: mov r12,0xe15a
0c7e36  cmp r12,0xe182
0c7e3a  jmpr cc_NC,0x0c7e5a
0c7e3c  movb RL1,0xcae4
0c7e40  cmpb RL1,#0x3
0c7e42  jmpr cc_NE,0x0c7e64
0c7e44  mov r13,0xe16a
0c7e48  add r13,0x670
0c7e4c  cmp r13,0xe15a
0c7e50  jmpr cc_NC,0x0c7e5a
0c7e52  jmpr cc_UC,0x0c7e64
0c7e54  LAB_0c7e54: bset 0xfd5e.0x3
0c7e56  cmp r12,#0x0
0c7e58  jmpr cc_SLT,0x0c7e64
0c7e5a  LAB_0c7e5a: movb RL1,#0x3
0c7e5c  movb 0xcae4,RL1
0c7e60  jmpr cc_UC,0x0c7e6a
0c7e62  LAB_0c7e62: bclr 0xfd5e.0x3
0c7e64  LAB_0c7e64: movb RL1,#0x1
0c7e66  movb 0xcae4,RL1
0c7e6a  LAB_0c7e6a: mov r12,0xe15a
0c7e6e  mov 0xe182,r12
0c7e72  rets
0c7e74  LAB_0c7e74: bclr 0xfd5e.0x3
0c7e76  movb RL1,#0x3
0c7e78  movb 0xcae4,RL1
0c7e7c  rets
*/
