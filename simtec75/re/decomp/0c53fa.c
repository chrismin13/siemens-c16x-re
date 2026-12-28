// air_outflow_psi_lookup @ 0c53fa  (134 bytes)

/* predicts next-step manifold pressure 0xD714 and ratio 0xD72A = D714/E098, looks up
   piecewise-linear St. Venant outflow coeff intercept 0xD730 (0x7170A) and slope 0xD732 (0x7172A)
    */

void air_outflow_psi_lookup(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar1 = lib_add_sat_s16(v_air_p_man_dp,DAT_00d720);
  uVar1 = lib_mul_s16_u16_shrn_sat(uVar1,v_air_dt_seg,0xe);
  uVar2 = lib_add_u16_s16_sat_u16(v_air_p_man,uVar1);
  v_air_p_man_next = uVar2;
  if (v_air_p_up <= uVar2) {
    if (v_air_p_up == 0) {
      v_air_p_man_next = 0;
    }
    else {
      v_air_p_man_next = v_air_p_up - 1;
    }
  }
  DAT_00d72a = lib_div_shl16_rnd_sat(uVar2,v_air_p_up);
  lib_axis_idx_a_u16((short)&c_air_psi_ratio_axis,0x1c,DAT_00d72a);
  v_air_psi_b = lib_split1d_step_u16((short)&m_psi_outflow_a,0x1c);
  v_air_psi_m = lib_split1d_step_u16((short)&m_psi_outflow_b,0x1c);
  return;
}


/* ---- disassembly ----
0c53fa  mov [-r0],r8
0c53fc  mov r12,0xd704
0c5400  mov r13,0xd720
0c5404  calls 0x0a4270
0c5408  mov r12,r4
0c540a  mov r13,0xd716
0c540e  mov r14,#0xe
0c5410  calls 0x0a4d58
0c5414  mov r13,r4
0c5416  mov r12,0xd702
0c541a  calls 0x0a42f4
0c541e  mov r8,r4
0c5420  cmp r8,0xe098
0c5424  jmpr cc_C,0x0c543c
0c5426  mov r12,0xe098
0c542a  cmp r12,#0x0
0c542c  jmpr cc_ULE,0x0c5436
0c542e  sub r12,#0x1
0c5430  mov 0xd714,r12
0c5434  jmpr cc_UC,0x0c5440
0c5436  LAB_0c5436: mov 0xd714,0xff1c
0c543a  jmpr cc_UC,0x0c5440
0c543c  LAB_0c543c: mov 0xd714,r8
0c5440  LAB_0c5440: mov r12,r8
0c5442  mov r13,0xe098
0c5446  calls 0x0a4504
0c544a  mov 0xd72a,r4
0c544e  mov r12,#0x1070
0c5452  mov r13,#0x1c
0c5456  mov r14,r4
0c5458  calls 0x0a3420
0c545c  mov r12,#0x170a
0c5460  mov r13,#0x1c
0c5464  calls 0x0a3364
0c5468  mov 0xd730,r4
0c546c  mov r12,#0x172a
0c5470  mov r13,#0x1c
0c5474  calls 0x0a3364
0c5478  mov 0xd732,r4
0c547c  mov r8,[r0+]
0c547e  ret
*/
