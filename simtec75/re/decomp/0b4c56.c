// tq_idle_exit_check @ 0b4c56  (138 bytes)

/* FD3E.12 released (low demand) with hysteresis; part of the released gate of eng_state_machine */

void tq_idle_exit_check(void)

{
  ushort uVar1;
  
  if ((v_mon_faults_c & 0x40) == 0) {
    if ((v_cru_flags & 0x4000) == 0) {
      lib_axis_set_a_u8(0x4c,0x1d,v_rpm32);
      uVar1 = lib_split1d_u16(0x2ce4,0x1e);
      if (v_demand_final < uVar1) {
        uVar1 = lib_sub_sat_u16(uVar1,c_idle_exit_hyst);
        if (uVar1 < v_demand_final) {
          return;
        }
LAB_0b4cda:
        v_cru_flags2 = v_cru_flags2 | 0x1000;
        return;
      }
    }
    else {
      if (v_pedal_demand == 0) {
        v_cru_flags2 = v_cru_flags2 & 0xefff | ((v_cru_flags2 & 2) >> 1) << 0xc;
        return;
      }
      lib_axis_set_a_u8(0x4c,0x1d,v_rpm32);
      uVar1 = lib_split1d_u16(0x2ce4,0x1e);
      if (v_pedal_demand < uVar1) {
        uVar1 = lib_sub_sat_u16(uVar1,c_idle_exit_hyst);
        if (uVar1 < v_pedal_demand) {
          return;
        }
        goto LAB_0b4cda;
      }
    }
  }
  v_cru_flags2 = v_cru_flags2 & 0xefff;
  return;
}


/* ---- disassembly ----
0b4c56  mov [-r0],r8
0b4c58  jb 0xfd28.0x6,0x0b4cc6
0b4c5c  jnb 0xfd3c.0xe,0x0b4ca2
0b4c60  mov r12,0xe4be
0b4c64  jmpr cc_EQ,0x0b4c9c
0b4c66  mov r12,#0x4c
0b4c6a  mov r13,#0x1d
0b4c6e  movbz r14,0xcada
0b4c72  calls 0x0a3002
0b4c76  mov r12,#0x2ce4
0b4c7a  mov r13,#0x1e
0b4c7e  calls 0x0a31a0
0b4c82  mov r8,r4
0b4c84  cmp r8,0xe4be
0b4c88  jmpr cc_ULE,0x0b4cc6
0b4c8a  mov r12,r8
0b4c8c  mov r13,0x5bc
0b4c90  calls 0x0a4eb2
0b4c94  cmp r4,0xe4be
0b4c98  jmpr cc_C,0x0b4cdc
0b4c9a  jmpr cc_UC,0x0b4cda
0b4c9c  LAB_0b4c9c: bmov 0xfd3e.0xc,0xfd3e.0x1
0b4ca0  jmpr cc_UC,0x0b4cdc
0b4ca2  LAB_0b4ca2: mov r12,#0x4c
0b4ca6  mov r13,#0x1d
0b4caa  movbz r14,0xcada
0b4cae  calls 0x0a3002
0b4cb2  mov r12,#0x2ce4
0b4cb6  mov r13,#0x1e
0b4cba  calls 0x0a31a0
0b4cbe  mov r8,r4
0b4cc0  cmp r8,0xe5ee
0b4cc4  jmpr cc_UGT,0x0b4cca
0b4cc6  LAB_0b4cc6: bclr 0xfd3e.0xc
0b4cc8  jmpr cc_UC,0x0b4cdc
0b4cca  LAB_0b4cca: mov r12,r8
0b4ccc  mov r13,0x5bc
0b4cd0  calls 0x0a4eb2
0b4cd4  cmp r4,0xe5ee
0b4cd8  jmpr cc_C,0x0b4cdc
0b4cda  LAB_0b4cda: bset 0xfd3e.0xc
0b4cdc  LAB_0b4cdc: mov r8,[r0+]
0b4cde  rets
*/
