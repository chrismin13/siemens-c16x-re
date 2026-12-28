// evap_purge_flow_ratelim @ 0b2e60  (114 bytes)

/* rate-limit purge flow with up/down maps 0x7C878/0x7C86C over air flow axis 0x712BA (verified) */

undefined2 evap_purge_flow_ratelim(undefined2 param_1,undefined2 param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  lib_axis_set_a_u16((short)&ax_evap_ctrl_transition_712ba,0x1c,v_air_flow_cyl);
  uVar1 = lib_split1d_u16(0x878,0x1f);
  uVar2 = lib_sub_sat_u16(param_1,param_2);
  if (uVar1 < uVar2) {
    param_1 = lib_add_sat_u16(param_2,uVar1);
  }
  else {
    uVar1 = lib_split1d_u16(0x86c,0x1f);
    uVar2 = lib_sub_sat_u16(param_2,param_1);
    if (uVar1 < uVar2) {
      param_1 = lib_sub_sat_u16(param_2,uVar1);
    }
  }
  return param_1;
}


/* ---- disassembly ----
0b2e60  mov [-r0],r9
0b2e62  mov [-r0],r8
0b2e64  mov [-r0],r6
0b2e66  mov r9,r13
0b2e68  mov r6,r12
0b2e6a  mov r12,#0x12ba
0b2e6e  mov r13,#0x1c
0b2e72  mov r14,0xd6e8
0b2e76  calls 0x0a30b6
0b2e7a  mov r12,#0x878
0b2e7e  mov r13,#0x1f
0b2e82  calls 0x0a31a0
0b2e86  mov r8,r4
0b2e88  mov r12,r6
0b2e8a  mov r13,r9
0b2e8c  calls 0x0a4eb2
0b2e90  cmp r4,r8
0b2e92  jmpr cc_ULE,0x0b2ea0
0b2e94  mov r12,r9
0b2e96  mov r13,r8
0b2e98  calls 0x0a42e6
0b2e9c  mov r8,r4
0b2e9e  jmpr cc_UC,0x0b2ec8
0b2ea0  LAB_0b2ea0: mov r12,#0x86c
0b2ea4  mov r13,#0x1f
0b2ea8  calls 0x0a31a0
0b2eac  mov r8,r4
0b2eae  mov r12,r9
0b2eb0  mov r13,r6
0b2eb2  calls 0x0a4eb2
0b2eb6  cmp r4,r8
0b2eb8  jmpr cc_ULE,0x0b2ec6
0b2eba  mov r12,r9
0b2ebc  mov r13,r8
0b2ebe  calls 0x0a4eb2
0b2ec2  mov r8,r4
0b2ec4  jmpr cc_UC,0x0b2ec8
0b2ec6  LAB_0b2ec6: mov r8,r6
0b2ec8  LAB_0b2ec8: mov r4,r8
0b2eca  mov r6,[r0+]
0b2ecc  mov r8,[r0+]
0b2ece  mov r9,[r0+]
0b2ed0  ret
*/
