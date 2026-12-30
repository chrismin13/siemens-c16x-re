// evap_vapor_gain_calc @ 0aa840  (210 bytes)

/* Computes adaptive EVAP vapor PT1 filter gain 0xCA1C from airflow map 0x91E4E (0xF701C); switches
   to fast-decay mode (0xFD2A.11, maps 0xF7028/0xFBDD8) on large lambda PI excursion (>0xF193E/42)
    */

void evap_vapor_gain_calc(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  
  uVar3 = v_fan_evap_flags_fd28;
  if ((((uVar3 & 0x20) != 0) && (sVar1 = v_evap_dp, DAT_0f1d50 < sVar1)) &&
     (uVar3 = v_evap_flow_raw, DAT_0f1a4e < uVar3)) {
    uVar4 = v_air_cyl_flow;
    uVar2 = lib_map1d_u16_x16(0x5e4e,uVar4);
    uVar3 = v_evap_flags_fd2a;
    if ((uVar3 & 0x800) == 0) {
      sVar1 = DAT_00c9f6;
      if ((sVar1 < DAT_0f193e) && (DAT_0f1942 < sVar1)) {
        v_evap_vapor_gain = uVar2;
      }
      else {
        uVar3 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar3 | 0x800;
        uVar4 = v_evap_vapor_conc;
        uVar4 = lib_map1d_u16_x16(0x5dde,uVar4);
        v_evap_vapor_gain = uVar4;
      }
    }
    else {
      uVar4 = v_evap_vapor_conc;
      lib_axis_set_a_u16(0xf40,0x3d,uVar4);
      uVar4 = lib_split1d_u16(0x3028,0x3d);
      lib_sub_sat_u16(uVar4,uVar2);
      lib_split1d_u16(0x3dd8,0x3e);
      uVar5 = lib_rt_mul_32x32();
      uVar4 = v_evap_vapor_gain;
      uVar3 = lib_sub_sat_u16(uVar4,uVar5);
      if (uVar2 < uVar3) {
        v_evap_vapor_gain = uVar3;
      }
      else {
        uVar3 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar3 & 0xf7ff;
        v_evap_vapor_gain = uVar2;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0aa840  mov [-r0],r9
0aa842  mov [-r0],r8
0aa844  mov [-r0],r7
0aa846  mov [-r0],r6
0aa848  jnb 0xfd28.0x5,0x0aa908
0aa84c  mov r4,0xc984
0aa850  cmp r4,0x1d50
0aa854  jmpr cc_SLE,0x0aa908
0aa856  mov r5,0xc992
0aa85a  cmp r5,0x1a4e
0aa85e  jmpr cc_ULE,0x0aa908
0aa860  mov r12,#0x5e4e
0aa864  mov r13,0xd04a
0aa868  calls 0x097dbc
0aa86c  mov r7,r4
0aa86e  jnb 0xfd2a.0xb,0x0aa8e0
0aa872  mov r12,#0xf40
0aa876  mov r13,#0x3d
0aa87a  mov r14,0xc9f0
0aa87e  calls 0x09749e
0aa882  mov r12,#0x3028
0aa886  mov r13,#0x3d
0aa88a  calls 0x0975b4
0aa88e  mov r12,r4
0aa890  mov r13,r7
0aa892  calls 0x09909e
0aa896  mov r5,#0x0
0aa898  mov r8,r4
0aa89a  mov r9,r5
0aa89c  mov r12,#0x3dd8
0aa8a0  mov r13,#0x3e
0aa8a4  calls 0x0975b4
0aa8a8  mov r5,#0x0
0aa8aa  mov r10,r8
0aa8ac  mov r11,r9
0aa8ae  calls 0x0df5ea
0aa8b2  mov r4,r5
0aa8b4  mov r5,0xff1c
0aa8b8  mov r8,r4
0aa8ba  mov r9,r5
0aa8bc  mov r12,0xca1c
0aa8c0  mov r13,r8
0aa8c2  calls 0x09909e
0aa8c6  mov r5,#0x0
0aa8c8  mov r8,r4
0aa8ca  mov r9,r5
0aa8cc  mov r6,r8
0aa8ce  cmp r6,r7
0aa8d0  jmpr cc_ULE,0x0aa8d8
0aa8d2  mov 0xca1c,r6
0aa8d6  jmpr cc_UC,0x0aa908
0aa8d8  LAB_0aa8d8: bclr 0xfd2a.0xb
0aa8da  mov 0xca1c,r7
0aa8de  jmpr cc_UC,0x0aa908
0aa8e0  LAB_0aa8e0: mov r4,0xc9f6
0aa8e4  cmp r4,0x193e
0aa8e8  jmpr cc_SGE,0x0aa8f0
0aa8ea  cmp r4,0x1942
0aa8ee  jmpr cc_SGT,0x0aa904
0aa8f0  LAB_0aa8f0: bset 0xfd2a.0xb
0aa8f2  mov r12,#0x5dde
0aa8f6  mov r13,0xc9f0
0aa8fa  calls 0x097dbc
0aa8fe  mov 0xca1c,r4
0aa902  jmpr cc_UC,0x0aa908
0aa904  LAB_0aa904: mov 0xca1c,r7
0aa908  LAB_0aa908: mov r6,[r0+]
0aa90a  mov r7,[r0+]
0aa90c  mov r8,[r0+]
0aa90e  mov r9,[r0+]
0aa910  rets
*/
