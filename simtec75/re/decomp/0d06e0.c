// thr_setpoint_limit @ 0d06e0  (150 bytes)

/* Limits the throttle target every 10 ms: 1) cut to cal 0x707FA to 0x707F8 (0 to 81 degrees); 2)
   with a pedal or throttle sensor fault (0xFD6A.9, 0xFDA4.12/.13) cap by map 0x7D96A over rpm: 12,
   26, 40, 45 degrees; 3) at most 10 degrees change per 10 ms pass against 0xE4B2 (cal 0x707F4 =
   1371); 4) soft approach to the stops: above cal 0x70802 = 80 degrees and below cal 0x707F0 = 0.4
   degrees only 0.2 degrees per pass towards the stop (cal 0x707F2 = 27). Results 0xE4B4 (0d0732),
   0xE4B6 (0d076e). 137.1 counts per degree */

void thr_setpoint_limit(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = lib_clamp_u16(v_thr_setpoint_raw,c_thr_sp_min,c_thr_sp_max);
  if ((((v_tps_start_flags & 0x200) != 0) || ((DAT_00fda4 & 0x1000) != 0)) ||
     (uVar2 = uVar1, (DAT_00fda4 & 0x2000) != 0)) {
    lib_axis_set_a_u8(0xed5,0x1c,v_rpm32);
    uVar2 = lib_split1d_u16(0x196a,0x1f);
    if (uVar1 <= uVar2) {
      uVar2 = uVar1;
    }
  }
  uVar1 = lib_ratelim_u16(uVar2,v_thr_setpoint_run,c_thr_sp_rate);
  v_thr_setpoint_rl = uVar1;
  if (c_thr_nearstop_a < uVar1) {
    uVar1 = lib_clamp_u16(v_thr_setpoint_run + c_thr_nearstop_c,c_thr_nearstop_a,uVar1);
  }
  else if (uVar1 < c_thr_nearstop_b) {
    uVar1 = lib_clamp_s16(v_thr_setpoint_run - c_thr_nearstop_c,uVar1,c_thr_nearstop_b);
  }
  v_thr_setpoint_lim = uVar1;
  return;
}


/* ---- disassembly ----
0d06e0  mov [-r0],r8
0d06e2  mov r12,0xe4b8
0d06e6  mov r13,0x7fa
0d06ea  mov r14,0x7f8
0d06ee  calls 0x0a478a
0d06f2  mov r8,r4
0d06f4  jb 0xfd6a.0x9,0x0d0700
0d06f8  jb 0xfda4.0xc,0x0d0700
0d06fc  jnb 0xfda4.0xd,0x0d0724
0d0700  LAB_0d0700: mov r12,#0xed5
0d0704  mov r13,#0x1c
0d0708  movbz r14,0xcada
0d070c  calls 0x0a3002
0d0710  mov r12,#0x196a
0d0714  mov r13,#0x1f
0d0718  calls 0x0a31a0
0d071c  mov r12,r4
0d071e  cmp r8,r12
0d0720  jmpr cc_ULE,0x0d0724
0d0722  mov r8,r12
0d0724  LAB_0d0724: mov r12,r8
0d0726  mov r13,0xe4b2
0d072a  mov r14,0x7f4
0d072e  calls 0x0a47b2
0d0732  mov 0xe4b4,r4
0d0736  mov r8,r4
0d0738  cmp r8,0x802
0d073c  jmpr cc_ULE,0x0d0754
0d073e  mov r12,0xe4b2
0d0742  add r12,0x7f2
0d0746  mov r13,0x802
0d074a  mov r14,r8
0d074c  calls 0x0a478a
0d0750  mov r8,r4
0d0752  jmpr cc_UC,0x0d076e
0d0754  LAB_0d0754: cmp r8,0x7f0
0d0758  jmpr cc_NC,0x0d076e
0d075a  mov r12,0xe4b2
0d075e  sub r12,0x7f2
0d0762  mov r13,r8
0d0764  mov r14,0x7f0
0d0768  calls 0x0a4756
0d076c  mov r8,r4
0d076e  LAB_0d076e: mov 0xe4b6,r8
0d0772  mov r8,[r0+]
0d0774  rets
*/
