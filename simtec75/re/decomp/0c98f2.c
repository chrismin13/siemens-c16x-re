// lam_mon_reset @ 0c98f2  (116 bytes)

/* eng_state_machine hook: clears O2/cat monitor accumulators 0xF582..0xF5EA and sets
   0xF5CE=max(0x71B38) */

void lam_mon_reset(void)

{
  byte bVar1;
  
  v_mon_flags_1 = v_mon_flags_1 & 0xfffe;
  DAT_00f5ca = 0;
  v_cat_mon_state = 0;
  DAT_00f5d0 = 0;
  DAT_00f5d2 = 0;
  DAT_00f5d4 = 0;
  bVar1 = lib_argmax_u16((short)&m_lam_mon_o2_amp_max,ax_lam_mon_reset_70b56);
  DAT_00f5ce = *(undefined2 *)((uint3)bVar1 * 2 + 0x71b38);
  v_cat_eff_metric_obj = 0;
  DAT_00f5d8 = 0;
  DAT_00f5da = 0;
  DAT_00f5dc = 0;
  DAT_00f5de = 0;
  DAT_00f5e0 = 0;
  DAT_00f5e4 = 0;
  v_cat_mon_samples = 0;
  DAT_00f5e6 = 0;
  DAT_00f5ea = 0;
  DAT_00f582 = 0;
  DAT_00f598 = 0;
  DAT_00f59a = 0;
  DAT_00f59e = 0;
  DAT_00f5a0 = 0;
  DAT_00f586 = 0;
  DAT_00f588 = 0;
  return;
}


/* ---- disassembly ----
0c98f2  bclr 0xfd62.0x0
0c98f4  mov 0xf5ca,0xff1c
0c98f8  movb 0xf5d7,0xff1c
0c98fc  mov 0xf5d0,0xff1c
0c9900  movb 0xf5d2,0xff1c
0c9904  mov 0xf5d4,0xff1c
0c9908  mov r12,#0x1b38
0c990c  movbz r13,0xb56
0c9910  calls 0x0a4c0a
0c9914  movbz r12,RL4
0c9916  shl r12,#0x1
0c9918  mov r13,[r12+#0x1b38]
0c991c  mov 0xf5ce,r13
0c9920  movb 0xf5d6,0xff1c
0c9924  mov 0xf5d8,0xff1c
0c9928  mov 0xf5da,0xff1c
0c992c  mov 0xf5dc,0xff1c
0c9930  mov 0xf5de,0xff1c
0c9934  mov 0xf5e0,0xff1c
0c9938  mov 0xf5e4,0xff1c
0c993c  mov 0xf5e8,0xff1c
0c9940  movb 0xf5e6,0xff1c
0c9944  mov 0xf5ea,0xff1c
0c9948  mov 0xf582,0xff1c
0c994c  mov 0xf598,0xff1c
0c9950  mov 0xf59a,0xff1c
0c9954  mov 0xf59e,0xff1c
0c9958  mov 0xf5a0,0xff1c
0c995c  mov 0xf586,0xff1c
0c9960  mov 0xf588,0xff1c
0c9964  rets
*/
