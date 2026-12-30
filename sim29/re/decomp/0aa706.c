// evap_vapor_conc_est @ 0aa706  (314 bytes)

/* Estimates canister hydrocarbon vapor concentration 0xCA1A and PT1-filtered 0xC9F0 (gain 0xCA1C)
   from lambda PI excursion 0xC9F6=0xCA0A-0xC9F8 and purge/air ratio (0xC996/98/92) */

void evap_vapor_conc_est(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  undefined4 uVar9;
  
  uVar6 = DAT_00ca0a;
  uVar7 = DAT_00c9f8;
  uVar6 = lib_sub_sat_s16(uVar6,uVar7);
  DAT_00c9f6 = uVar6;
  uVar7 = v_evap_air_biquad;
  uVar7 = lib_mul_s16_u16_shr16(uVar6,uVar7);
  uVar6 = lib_div_s16_u16_rnd_l(uVar7,DAT_0f1a5a);
  DAT_00ca0e = uVar6;
  uVar7 = DAT_00c9fa;
  uVar7 = lib_add_u16_s16_sat_u16(uVar7,uVar6);
  DAT_00ca0c = uVar7;
  uVar8 = v_fan_evap_flags_fd28;
  if (((uVar8 & 0x20) != 0) && (sVar1 = v_evap_dp, DAT_0f1d50 < sVar1)) {
    uVar8 = v_evap_vap_biquad;
    if (DAT_0f1a4e < uVar8) {
      uVar7 = DAT_00ca0e;
      uVar9 = lib_rt_div_s32();
      DAT_00ca16 = (short)uVar9;
      DAT_00ca18 = (short)((uint)uVar9 >> 0x10);
    }
    uVar8 = v_evap_flow_raw;
    if (DAT_0f1a4e < uVar8) {
      uVar7 = DAT_00c9fa;
      uVar7 = v_evap_flow_raw;
      uVar9 = lib_rt_div_s32();
      DAT_00ca12 = (short)uVar9;
      DAT_00ca14 = (short)((uint)uVar9 >> 0x10);
    }
    uVar2 = DAT_00ca12;
    sVar1 = DAT_00ca14;
    uVar3 = DAT_00ca16;
    uVar8 = uVar2 + uVar3;
    sVar4 = DAT_00ca18;
    sVar1 = sVar1 + sVar4 + (ushort)CARRY2(uVar2,uVar3);
    uVar7 = v_evap_vapor_raw;
    if ((sVar1 < 0) || ((sVar1 < 1 && (uVar8 != 0xffff)))) {
      if ((sVar1 < 1) && ((sVar1 < 0 || (uVar8 == 0)))) {
        v_evap_vapor_raw = 0;
      }
      else {
        if (DAT_0f1894 <= uVar8) {
          uVar8 = DAT_0f1894;
        }
        v_evap_vapor_raw = uVar8;
      }
    }
    else {
      v_evap_vapor_raw = DAT_0f1894;
    }
    uVar6 = v_evap_vapor_raw;
    uVar8 = lib_absdiff_u16(uVar6,uVar7);
    if (DAT_0f1890 < uVar8) {
      uVar8 = PSW;
      PSW = uVar8 | 0x40;
    }
    else {
      uVar8 = PSW;
      PSW = uVar8 & 0xffbf;
    }
    uVar2 = PSW;
    uVar8 = v_evap_flags_fd2a;
    v_evap_flags_fd2a = uVar8 & 0xff7f | ((uVar2 & 0x40) >> 6) << 7;
    uVar8 = v_evap_flow_raw;
    if (DAT_0f1a4e < uVar8) {
      uVar7 = v_evap_vapor_conc;
      uVar6 = v_evap_vapor_raw;
      uVar5 = v_evap_vapor_gain;
      uVar7 = lib_lerp_u16(uVar7,uVar6,uVar5);
      v_evap_vapor_conc = uVar7;
    }
  }
  return;
}


/* ---- disassembly ----
0aa706  mov [-r0],r9
0aa708  mov [-r0],r8
0aa70a  mov [-r0],r7
0aa70c  mov r12,0xca0a
0aa710  mov r13,0xc9f8
0aa714  calls 0x09904a
0aa718  mov 0xc9f6,r4
0aa71c  mov r12,r4
0aa71e  mov r13,0xc996
0aa722  calls 0x098cfc
0aa726  mov r12,r4
0aa728  mov r13,0x1a5a
0aa72c  calls 0x0986d2
0aa730  mov 0xca0e,r4
0aa734  mov r12,0xc9fa
0aa738  mov r13,r4
0aa73a  calls 0x0984de
0aa73e  mov 0xca0c,r4
0aa742  jb 0xfd28.0x5,0x0aa74a
0aa746  jmpa cc_UC,0x0aa838
0aa74a  LAB_0aa74a: mov r5,0xc984
0aa74e  cmp r5,0x1d50
0aa752  jmpa cc_SLE,0x0aa838
0aa756  mov r2,0xc998
0aa75a  cmp r2,0x1a4e
0aa75e  jmpr cc_ULE,0x0aa784
0aa760  mov r4,0xca0e
0aa764  mov r5,r4
0aa766  ashr r5,#0xf
0aa768  mov r3,r4
0aa76a  shl r4,#0xf
0aa76c  shl r5,#0xf
0aa76e  shr r3,#0x1
0aa770  or r5,r3
0aa772  mov r3,#0x0
0aa774  mov r10,r2
0aa776  mov r11,r3
0aa778  calls 0x0df60a
0aa77c  mov 0xca16,r4
0aa780  mov 0xca18,r5
0aa784  LAB_0aa784: mov r4,0xc992
0aa788  cmp r4,0x1a4e
0aa78c  jmpr cc_ULE,0x0aa7b0
0aa78e  mov r4,0xc9fa
0aa792  mov r5,#0x0
0aa794  mov r2,r4
0aa796  shl r4,#0xf
0aa798  shl r5,#0xf
0aa79a  shr r2,#0x1
0aa79c  or r5,r2
0aa79e  mov r10,0xc992
0aa7a2  mov r11,#0x0
0aa7a4  calls 0x0df60a
0aa7a8  mov 0xca12,r4
0aa7ac  mov 0xca14,r5
0aa7b0  LAB_0aa7b0: mov r7,0xca12
0aa7b4  mov r8,0xca14
0aa7b8  add r7,0xca16
0aa7bc  addc r8,0xca18
0aa7c0  mov r9,0xca1a
0aa7c4  cmp r8,#0x0
0aa7c6  jmpr cc_SLT,0x0aa7da
0aa7c8  jmpr cc_SGT,0x0aa7d0
0aa7ca  cmp r7,#0xffff
0aa7ce  jmpr cc_C,0x0aa7da
0aa7d0  LAB_0aa7d0: mov r4,0x1894
0aa7d4  mov 0xca1a,r4
0aa7d8  jmpr cc_UC,0x0aa800
0aa7da  LAB_0aa7da: cmp r8,#0x0
0aa7dc  jmpr cc_SGT,0x0aa7ea
0aa7de  jmpr cc_SLT,0x0aa7e4
0aa7e0  cmp r7,#0x0
0aa7e2  jmpr cc_UGT,0x0aa7ea
0aa7e4  LAB_0aa7e4: mov 0xca1a,0xff1c
0aa7e8  jmpr cc_UC,0x0aa800
0aa7ea  LAB_0aa7ea: mov r4,r7
0aa7ec  cmp r4,0x1894
0aa7f0  jmpr cc_NC,0x0aa7f8
0aa7f2  jmpr cc_UC,0x0aa7f4
0aa7f4  LAB_0aa7f4: mov r4,r7
0aa7f6  jmpr cc_UC,0x0aa7fc
0aa7f8  LAB_0aa7f8: mov r4,0x1894
0aa7fc  LAB_0aa7fc: mov 0xca1a,r4
0aa800  LAB_0aa800: mov r12,0xca1a
0aa804  mov r13,r9
0aa806  calls 0x099070
0aa80a  cmp r4,0x1890
0aa80e  jmpr cc_ULE,0x0aa814
0aa810  bset 0xff10.0x6
0aa812  jmpr cc_UC,0x0aa816
0aa814  LAB_0aa814: bclr 0xff10.0x6
0aa816  LAB_0aa816: bmov 0xfd2a.0x7,0xff10.0x6
0aa81a  mov r4,0xc992
0aa81e  cmp r4,0x1a4e
0aa822  jmpr cc_ULE,0x0aa838
0aa824  mov r12,0xc9f0
0aa828  mov r13,0xca1a
0aa82c  mov r14,0xca1c
0aa830  calls 0x098580
0aa834  mov 0xc9f0,r4
0aa838  LAB_0aa838: mov r7,[r0+]
0aa83a  mov r8,[r0+]
0aa83c  mov r9,[r0+]
0aa83e  rets
*/
