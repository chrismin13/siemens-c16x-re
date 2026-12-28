// sys_ols_reset_pct @ 0cc30e  (176 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* called by sys_ols_task_1s: resets all Oil Life System remaining counters to param_1% of cal
   limits (0x7074E/6CE/56A/56C/558/556) */

void sys_ols_reset_pct(undefined1 param_1)

{
  DAT_00e434 = lib_muldiv_u16_rnd_sat(c_ols_days_max,param_1,100);
  v_ols_rem_days = lib_muldiv_u16_rnd_sat(c_ols_rev_therm_max,param_1,100);
  _DAT_00e69a = lib_muldiv_u16_rnd_sat(c_ols_dist_max_km,param_1,100);
  _DAT_00e698 = _DAT_00e69a << 3;
  _DAT_00e69a = _DAT_00e69a >> 0xd;
  _DAT_00e69e = lib_muldiv_u16_rnd_sat(c_ols_dist_aged_km,param_1,100);
  _DAT_00e69c = _DAT_00e69e << 3;
  _DAT_00e69e = _DAT_00e69e >> 0xd;
  v_ols_rem_fuel1 = lib_muldiv_u16_rnd_sat(c_ols_shorttrip_max,param_1,100);
  v_ols_rem_fuel2 = lib_muldiv_u16_rnd_sat(c_ols_coldstart_max,param_1,100);
  v_ols_limit_mask = 0;
  DAT_00e420 = 0;
  DAT_00e42c = 0;
  v_ols_rem_dist = DAT_00e434;
  DAT_00cb2e = 0xff;
  v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xfe7f;
  return;
}


/* ---- disassembly ----
0cc30e  mov [-r0],r6
0cc310  mov r6,r12
0cc312  mov r12,0x74e
0cc316  movbz r13,RL6
0cc318  mov r14,#0x64
0cc31c  calls 0x0a461a
0cc320  mov 0xe434,r4
0cc324  mov r12,0x6ce
0cc328  movbz r13,RL6
0cc32a  mov r14,#0x64
0cc32e  calls 0x0a461a
0cc332  mov 0xe42e,r4
0cc336  mov r12,0x56a
0cc33a  movbz r13,RL6
0cc33c  mov r14,#0x64
0cc340  calls 0x0a461a
0cc344  mov r12,#0x0
0cc346  mov r13,r4
0cc348  shl r4,#0x3
0cc34a  shl r12,#0x3
0cc34c  shr r13,#0xd
0cc34e  or r12,r13
0cc350  mov 0xe698,r4
0cc354  mov 0xe69a,r12
0cc358  mov r12,0x56c
0cc35c  movbz r13,RL6
0cc35e  mov r14,#0x64
0cc362  calls 0x0a461a
0cc366  mov r12,#0x0
0cc368  mov r13,r4
0cc36a  shl r4,#0x3
0cc36c  shl r12,#0x3
0cc36e  shr r13,#0xd
0cc370  or r12,r13
0cc372  mov 0xe69c,r4
0cc376  mov 0xe69e,r12
0cc37a  mov r12,0x558
0cc37e  movbz r13,RL6
0cc380  mov r14,#0x64
0cc384  calls 0x0a461a
0cc388  mov 0xe41c,r4
0cc38c  mov r12,0x556
0cc390  movbz r13,RL6
0cc392  mov r14,#0x64
0cc396  calls 0x0a461a
0cc39a  mov 0xe41a,r4
0cc39e  movb 0xcb30,0xff1c
0cc3a2  mov 0xe420,0xff1c
0cc3a6  mov 0xe42c,0xff1c
0cc3aa  mov r6,0xe434
0cc3ae  mov 0xe426,r6
0cc3b2  movb 0xcb2e,0xff1e
0cc3b6  bclr 0xfd64.0x8
0cc3b8  bclr 0xfd64.0x7
0cc3ba  mov r6,[r0+]
0cc3bc  rets
*/
