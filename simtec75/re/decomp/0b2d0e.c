// evap_purge_flow_calc @ 0b2d0e  (338 bytes)

/* compute purge vapour flow 0xD178/0xD17A by state 0xD01E/0xD020 and per-stroke ticks 0xD176
   (subtracted in 0d5f32 0d6230) (verified) */

void evap_purge_flow_calc(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  if ((v_evap_flags & 0x80) == 0) {
    v_purge_per_stroke = 0;
    v_purge_flow = 0;
    DAT_00d17a = 0;
    return;
  }
  uVar1 = v_purge_flow;
  uVar2 = DAT_00d17a;
  switch(v_evap_state) {
  case 1:
  case 2:
    if ((v_evap_substate == 3) || (v_evap_substate == 4)) {
      uVar2 = lib_mul_u16_shr16(DAT_00d030,DAT_00d034);
      v_purge_flow = lib_mul_u16_shrn_sat(uVar2,v_air_flow_cyl >> 1,4);
      uVar2 = lib_mul_u16_shrn_sat(uVar2,v_evap_air_flow_dly >> 1,4);
      uVar1 = v_purge_flow;
      break;
    }
    if ((((v_evap_substate == 5) || (v_evap_substate == 7)) || (v_evap_substate == 6)) ||
       (v_evap_substate == 8)) {
      uVar1 = lib_mul_u16_shrn_sat(v_evap_flow_cyl,DAT_00d02e,0xd);
      uVar2 = DAT_00d17a;
      break;
    }
  case 6:
    v_purge_flow = 0;
    DAT_00d17a = 0;
    uVar1 = v_purge_flow;
    uVar2 = DAT_00d17a;
    break;
  case 3:
    uVar2 = lib_mul_u16_shr16(DAT_00d030,DAT_00d034);
    uVar1 = lib_mul_u16_shrn_sat(uVar2,v_air_flow_cyl >> 1,4);
    uVar2 = lib_mul_u16_shrn_sat(uVar2,v_evap_air_flow_dly >> 1,4);
    if ((v_evap_flags & 1) != 0) break;
    v_purge_flow = evap_purge_flow_ratelim(uVar1,v_purge_flow);
    goto LAB_0b2e1a;
  case 4:
  case 5:
    uVar2 = lib_mul_u16_shrn_sat(v_evap_can_load,v_evap_flow_cyl,0xd);
    v_purge_flow = evap_purge_flow_ratelim(uVar2,v_purge_flow);
    uVar2 = lib_mul_u16_shrn_sat(v_evap_can_load,DAT_00d076,0xd);
LAB_0b2e1a:
    uVar2 = evap_purge_flow_ratelim(uVar2,DAT_00d17a);
    uVar1 = v_purge_flow;
    break;
  default:
    break;
  }
  DAT_00d17a = uVar2;
  v_purge_flow = uVar1;
  v_purge_per_stroke =
       lib_muldiv_u16_rnd_sat(v_purge_flow >> 2,c_evap_flow_to_fuel_k >> 1,v_rpm << 3);
  return;
}


/* ---- disassembly ----
0b2d0e  mov [-r0],r9
0b2d10  mov [-r0],r8
0b2d12  jb 0xfd26.0x7,0x0b2d1a
0b2d16  jmpa cc_UC,0x0b2e4e
0b2d1a  LAB_0b2d1a: mov r12,0xd01e
0b2d1e  sub r12,#0x1
0b2d20  cmp r12,#0x5
0b2d22  jmpa cc_UGT,0x0b2e32
0b2d26  shl r12,#0x1
0b2d28  add r12,#0x8c5e
0b2d2c  mov r12,[r12]
0b2d2e  switchD: jmpi cc_UC,[r12]
0b2d30  caseD_1: mov r8,0xd020
0b2d34  cmp r8,#0x3
0b2d36  jmpr cc_EQ,0x0b2d3c
0b2d38  cmp r8,#0x4
0b2d3a  jmpr cc_NE,0x0b2d72
0b2d3c  LAB_0b2d3c: mov r12,0xd030
0b2d40  mov r13,0xd034
0b2d44  calls 0x0a4b74
0b2d48  mov r8,r4
0b2d4a  mov r12,r8
0b2d4c  mov r13,0xd6e8
0b2d50  shr r13,#0x1
0b2d52  mov r14,#0x4
0b2d54  calls 0x0a4b52
0b2d58  mov 0xd178,r4
0b2d5c  mov r12,r8
0b2d5e  mov r13,0xd032
0b2d62  shr r13,#0x1
0b2d64  mov r14,#0x4
0b2d66  calls 0x0a4b52
0b2d6a  mov 0xd17a,r4
0b2d6e  caseD_cb: jmpa cc_UC,0x0b2e32
0b2d72  LAB_0b2d72: mov r8,0xd020
0b2d76  cmp r8,#0x5
0b2d78  jmpr cc_EQ,0x0b2d8a
0b2d7a  cmp r8,#0x7
0b2d7c  jmpr cc_EQ,0x0b2d8a
0b2d7e  cmp r8,#0x6
0b2d80  jmpr cc_EQ,0x0b2d8a
0b2d82  cmp r8,#0x8
0b2d86  jmpa cc_NE,0x0b2e2a
0b2d8a  LAB_0b2d8a: mov r12,0xd074
0b2d8e  mov r13,0xd02e
0b2d92  mov r14,#0xd
0b2d94  calls 0x0a4b52
0b2d98  mov 0xd178,r4
0b2d9c  jmpa cc_UC,0x0b2e32
0b2da0  caseD_3: mov r12,0xd030
0b2da4  mov r13,0xd034
0b2da8  calls 0x0a4b74
0b2dac  mov r8,r4
0b2dae  mov r12,r8
0b2db0  mov r13,0xd6e8
0b2db4  shr r13,#0x1
0b2db6  mov r14,#0x4
0b2db8  calls 0x0a4b52
0b2dbc  mov r9,r4
0b2dbe  caseD_c7: mov r12,r8
0b2dc0  mov r13,0xd032
0b2dc4  shr r13,#0x1
0b2dc6  mov r14,#0x4
0b2dc8  calls 0x0a4b52
0b2dcc  mov r8,r4
0b2dce  jnb 0xfd26.0x0,0x0b2ddc
0b2dd2  mov 0xd178,r9
0b2dd6  mov 0xd17a,r8
0b2dda  jmpr cc_UC,0x0b2e32
0b2ddc  LAB_0b2ddc: mov r12,r9
0b2dde  mov r13,0xd178
0b2de2  calla cc_UC,0x0b2e60
0b2de6  mov 0xd178,r4
0b2dea  jmpr cc_UC,0x0b2e1a
0b2dec  caseD_4: mov r12,0xd02a
0b2df0  mov r13,0xd074
0b2df4  mov r14,#0xd
0b2df6  calls 0x0a4b52
0b2dfa  mov r8,r4
0b2dfc  mov r12,r8
0b2dfe  mov r13,0xd178
0b2e02  calla cc_UC,0x0b2e60
0b2e06  mov 0xd178,r4
0b2e0a  mov r12,0xd02a
0b2e0e  mov r13,0xd076
0b2e12  mov r14,#0xd
0b2e14  calls 0x0a4b52
0b2e18  mov r8,r4
0b2e1a  LAB_0b2e1a: mov r12,r8
0b2e1c  mov r13,0xd17a
0b2e20  calla cc_UC,0x0b2e60
0b2e24  mov 0xd17a,r4
0b2e28  jmpr cc_UC,0x0b2e32
0b2e2a  caseD_6: mov 0xd178,0xff1c
0b2e2e  mov 0xd17a,0xff1c
0b2e32  default: mov r12,0xd178
0b2e36  shr r12,#0x2
0b2e38  mov r13,0x5e2
0b2e3c  shr r13,#0x1
0b2e3e  mov r14,0xe15a
0b2e42  shl r14,#0x3
0b2e44  calls 0x0a461a
0b2e48  mov 0xd176,r4
0b2e4c  jmpr cc_UC,0x0b2e5a
0b2e4e  LAB_0b2e4e: mov 0xd178,0xff1c
0b2e52  mov 0xd17a,0xff1c
0b2e56  mov 0xd176,0xff1c
0b2e5a  LAB_0b2e5a: mov r8,[r0+]
0b2e5c  mov r9,[r0+]
0b2e5e  rets
*/
