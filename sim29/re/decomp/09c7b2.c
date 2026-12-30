// tq_psp_load_res_20ms @ 09c7b2  (200 bytes)

/* 10 ms /2 = 20 ms (task 0x15 0d28aa): computes power-steering pump air torque reserve v_tq_psp_res
   (0xC8BC -> 0da416) via 2D 9109e * ECT 9107e, and PSP drag loss v_tq_psp_loss (0xC8BA -> 0d8f92)
   via 91086/9108e * time decay 91096 when PSP switch 0xFD5E.15 active */

void tq_psp_load_res_20ms(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  undefined2 uVar7;
  
  uVar5 = v_tq_revlim_ac_flags;
  uVar2 = v_tq_revlim_ac_flags;
  v_tq_revlim_ac_flags = uVar2 & 0xff7f | ((uVar5 & 0x80) >> 7 ^ 1) << 7;
  uVar5 = v_tq_revlim_ac_flags;
  if ((uVar5 & 0x80) != 0) {
    uVar7 = v_psp_hold_tmr;
    uVar4 = lib_sub_sat_u16(c_psp_hold_20ms,uVar7);
    uVar3 = v_ect;
    uVar5 = lib_map1d_u8_x8(0x507e,uVar3);
    uVar7 = v_rpm_u16;
    sVar6 = lib_map2d_u16_x16y16(0x509e,uVar4,uVar7);
    uVar7 = lib_mul_s16_shr8_sat(sVar6 + -0x8000,(uVar5 & 0xff) << 2);
    v_tq_psp_res = uVar7;
    uVar5 = v_obd_lam_psp_flags;
    if ((uVar5 & 0x8000) == 0) {
      v_tq_psp_loss = 0;
      DAT_00e010 = 0;
    }
    else {
      uVar5 = v_idle_flags;
      if ((uVar5 & 0x10) == 0) {
        uVar3 = DAT_00e010;
        uVar3 = lib_map1d_u8_x8(0x5096,uVar3);
        uVar7 = v_rpm_u16;
        sVar6 = lib_map1d_u16_x16(0x508e,uVar7);
        uVar7 = lib_mul_s16_u8_shr7_sat(sVar6 + -0x8000,uVar3);
        v_tq_psp_loss = uVar7;
      }
      else {
        uVar3 = DAT_00e010;
        uVar3 = lib_map1d_u8_x8(0x5096,uVar3);
        uVar7 = v_rpm_u16;
        sVar6 = lib_map1d_u16_x16(0x5086,uVar7);
        uVar7 = lib_mul_s16_u8_shr7_sat(sVar6 + -0x8000,uVar3);
        v_tq_psp_loss = uVar7;
      }
      cVar1 = DAT_00e010;
      if (cVar1 != -1) {
        DAT_00e010 = cVar1 + '\x01';
      }
    }
  }
  return;
}


/* ---- disassembly ----
09c7b2  mov [-r0],r9
09c7b4  bxor 0xfd14.0x7,0xfd1e.0x0
09c7b8  jnb 0xfd14.0x7,0x09c876
09c7bc  mov r12,0x1ed4
09c7c0  mov r13,0xe48e
09c7c4  calls 0x09909e
09c7c8  mov r9,r4
09c7ca  mov r12,#0x507e
09c7ce  movbz r13,0xe30e
09c7d2  calls 0x0979ca
09c7d6  movbz r4,RL4
09c7d8  shl r4,#0x2
09c7da  mov [-r0],r4
09c7dc  mov r12,#0x509e
09c7e0  mov r13,r9
09c7e2  mov r14,0xd198
09c7e6  calls 0x09778e
09c7ea  mov r12,r4
09c7ec  add r12,#0x8000
09c7f0  mov r13,[r0+]
09c7f2  calls 0x098d14
09c7f6  mov 0xc8bc,r4
09c7fa  jnb 0xfd5e.0xf,0x09c86e
09c7fe  jnb 0xfd3c.0x4,0x09c830
09c802  mov r12,#0x5096
09c806  movbz r13,0xe010
09c80a  calls 0x0979ca
09c80e  movbz r4,RL4
09c810  mov [-r0],r4
09c812  mov r12,#0x5086
09c816  mov r13,0xd198
09c81a  calls 0x097dbc
09c81e  mov r12,r4
09c820  add r12,#0x8000
09c824  mov r13,[r0+]
09c826  calls 0x098ab8
09c82a  mov 0xc8ba,r4
09c82e  jmpr cc_UC,0x09c85c
09c830  LAB_09c830: mov r12,#0x5096
09c834  movbz r13,0xe010
09c838  calls 0x0979ca
09c83c  movbz r4,RL4
09c83e  mov [-r0],r4
09c840  mov r12,#0x508e
09c844  mov r13,0xd198
09c848  calls 0x097dbc
09c84c  mov r12,r4
09c84e  add r12,#0x8000
09c852  mov r13,[r0+]
09c854  calls 0x098ab8
09c858  mov 0xc8ba,r4
09c85c  LAB_09c85c: movb RL4,0xe010
09c860  cmpb RL4,#0xff
09c864  jmpr cc_EQ,0x09c876
09c866  addb RL4,#0x1
09c868  movb 0xe010,RL4
09c86c  jmpr cc_UC,0x09c876
09c86e  LAB_09c86e: mov 0xc8ba,0xff1c
09c872  movb 0xe010,0xff1c
09c876  LAB_09c876: mov r9,[r0+]
09c878  rets
*/
