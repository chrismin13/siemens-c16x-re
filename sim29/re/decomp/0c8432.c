// air_area_pi_ctrl @ 0c8432  (518 bytes)

/* Segment (0c7c3e, 518B): MAF-driven throttle-area PI controller (0xD098 P + 0xD080 I -> 0xD07E) &
   effective throttle area 0xD07C = A_thr*(1+(PI+w*mult)/32768)+add */

void air_area_pi_ctrl(void)

{
  undefined2 uVar1;
  ushort uVar2;
  char cVar3;
  char cVar4;
  undefined1 uVar5;
  ushort uVar6;
  short sVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  
  cVar3 = DAT_00e257;
  if (cVar3 == '\0') {
    uVar2 = v_air_flags;
    v_air_flags = uVar2 | 0x10;
    uVar5 = v_rpm_u8;
    sVar7 = v_air_thr_rate;
    uVar5 = lib_map2d_u8_x8y16(0x74ae,uVar5,sVar7 + -0x8000);
    DAT_00e257 = uVar5;
  }
  else {
    cVar3 = DAT_00e257;
    DAT_00e257 = cVar3 + -1;
    uVar2 = v_air_flags;
    v_air_flags = uVar2 & 0xffef;
  }
  uVar2 = v_air_seg_cnt;
  if (uVar2 < DAT_0f1912) {
    DAT_00d098 = 0;
    v_air_pi_int = 0;
    v_air_pi_out = 0;
  }
  else {
    cVar3 = DAT_00e259;
    if (cVar3 == '\x01') {
      uVar2 = v_air_flags;
      if ((uVar2 & 0x400) == 0) {
        cVar3 = DAT_00e258;
        if (cVar3 == '\x02') {
          v_air_pi_int = 0;
        }
        uVar2 = v_air_flags;
        if ((uVar2 & 0x800) == 0) {
          DAT_00d098 = 0;
          v_air_pi_int = 0;
          v_air_pi_out = 0;
        }
        else {
          uVar2 = v_air_flags;
          if (((uVar2 & 0x200) == 0) ||
             ((uVar2 = v_air_flags, (uVar2 & 0x200) != 0 && (DAT_0f2289 == '\0')))) {
            uVar2 = v_air_flags;
            if ((uVar2 & 0x10) == 0) {
              DAT_00d098 = 0;
            }
            else {
              uVar9 = v_air_maf_err;
              uVar8 = DAT_00d0a0;
              uVar9 = lib_mul_s16_u16_shrn_sat(uVar9,uVar8,8);
              DAT_00d098 = uVar9;
              uVar8 = DAT_00d0a2;
              uVar9 = v_air_maf_err;
              uVar8 = air_pi_int_step_scale(uVar8,uVar9,5);
              uVar9 = v_air_pi_int;
              uVar9 = lib_add_sat_s16(uVar9,uVar8);
              uVar9 = lib_clamp_s16(uVar9,DAT_0f1824,DAT_0f1822);
              v_air_pi_int = uVar9;
            }
          }
          else {
            DAT_00d098 = 0;
          }
          uVar8 = DAT_00d098;
          uVar9 = v_air_pi_int;
          uVar9 = lib_add_sat_s16(uVar8,uVar9);
          v_air_pi_out = uVar9;
        }
      }
      else {
        DAT_00d098 = 0;
        v_air_pi_int = 0;
        v_air_pi_out = 0;
      }
      if (DAT_0f2232 == '\x01') {
        uVar8 = v_air_psi_slope;
        uVar1 = v_air_map_model;
        uVar9 = v_air_psi_intercept;
        uVar6 = lib_muldiv_u16_rnd_sat(uVar8,uVar1,uVar9);
        uVar2 = v_air_p_upstream;
        if (uVar6 < uVar2) {
          sVar7 = v_air_p_upstream;
          uVar9 = v_air_pi_int;
          uVar9 = lib_muldiv_s16_u16_u16_trunc_sat(uVar9,sVar7 - uVar6,0x2000);
          DAT_00d07a = uVar9;
        }
        else {
          sVar7 = v_air_p_upstream;
          uVar9 = v_air_pi_int;
          sVar7 = lib_muldiv_s16_u16_u16_trunc_sat(uVar9,uVar6 - sVar7,0x2000);
          DAT_00d07a = -sVar7;
        }
      }
      else {
        DAT_00d07a = 0;
      }
    }
    else if (cVar3 == '\x02') {
      if (DAT_0f2232 == '\x01') {
        v_air_pi_int = 0;
      }
      else {
        sVar7 = v_air_pi_int;
        if (sVar7 != 0) {
          uVar9 = lib_ratelim_s16(0,sVar7,DAT_0f1b46);
          v_air_pi_int = uVar9;
        }
      }
      sVar7 = DAT_00d098;
      if (sVar7 != 0) {
        uVar9 = lib_ratelim_s16(0,sVar7,DAT_0f1b46);
        DAT_00d098 = uVar9;
      }
      uVar9 = v_air_pi_int;
      uVar8 = DAT_00d098;
      uVar9 = lib_add_sat_s16(uVar9,uVar8);
      v_air_pi_out = uVar9;
      cVar4 = DAT_00e259;
      cVar3 = DAT_00e258;
      if (cVar4 == cVar3) {
        DAT_00d07a = 0;
      }
    }
    else {
      DAT_00d07a = 0;
    }
  }
  uVar5 = DAT_00e259;
  DAT_00e258 = uVar5;
  uVar9 = v_air_pratio;
  uVar5 = lib_map1d_u8_x16(0x746e,uVar9);
  uVar9 = v_air_area_mult_nvm;
  uVar8 = lib_mul_s16_u8_shr8(uVar9,uVar5);
  v_air_area_mult_w = uVar8;
  uVar9 = v_air_pi_out;
  uVar8 = lib_add_sat_s16(uVar8,uVar9);
  uVar9 = v_air_thr_flow_map;
  uVar8 = lib_mul_s16_u16_shr16(uVar8,uVar9);
  uVar9 = v_air_thr_flow_map;
  uVar8 = lib_add_u16_s16_sat_u16(uVar9,uVar8);
  uVar9 = v_air_area_add_nvm;
  uVar9 = lib_add_u16_s16_sat_u16(uVar8,uVar9);
  v_air_area_eff = uVar9;
  return;
}


/* ---- disassembly ----
0c8432  mov [-r0],r9
0c8434  movb RL4,0xe257
0c8438  cmpb RL4,#0x0
0c843a  jmpr cc_NE,0x0c8458
0c843c  bset 0xfd4e.0x4
0c843e  mov r12,#0x74ae
0c8442  movbz r13,0xe2c0
0c8446  mov r14,0xd0ca
0c844a  add r14,#0x8000
0c844e  calls 0x097a54
0c8452  movb 0xe257,RL4
0c8456  jmpr cc_UC,0x0c845e
0c8458  LAB_0c8458: addb 0xe257,0xff1e
0c845c  bclr 0xfd4e.0x4
0c845e  LAB_0c845e: mov r4,0xd064
0c8462  cmp r4,0x1912
0c8466  jmpa cc_C,0x0c85d8
0c846a  movb RL4,0xe259
0c846e  cmpb RL4,#0x1
0c8470  jmpr cc_EQ,0x0c847c
0c8472  cmpb RL4,#0x2
0c8474  jmpa cc_EQ,0x0c8574
0c8478  jmpa cc_UC,0x0c85d2
0c847c  LAB_0c847c: jb 0xfd4e.0xa,0x0c850c
0c8480  movb RL4,0xe258
0c8484  cmpb RL4,#0x2
0c8486  jmpr cc_NE,0x0c848c
0c8488  mov 0xd080,0xff1c
0c848c  LAB_0c848c: jnb 0xfd4e.0xb,0x0c84fe
0c8490  jnb 0xfd4e.0x9,0x0c84a0
0c8494  jnb 0xfd4e.0x9,0x0c84e8
0c8498  movb RL4,0x2289
0c849c  cmpb RL4,#0x0
0c849e  jmpr cc_NE,0x0c84e8
0c84a0  LAB_0c84a0: jnb 0xfd4e.0x4,0x0c84e2
0c84a4  mov r12,0xd08c
0c84a8  mov r13,0xd0a0
0c84ac  mov r14,#0x8
0c84ae  calls 0x098ece
0c84b2  mov 0xd098,r4
0c84b6  mov r12,0xd0a2
0c84ba  mov r13,0xd08c
0c84be  mov r14,#0x5
0c84c0  calla cc_UC,0x0c885a
0c84c4  mov r13,r4
0c84c6  mov r12,0xd080
0c84ca  calls 0x0984b2
0c84ce  mov r12,r4
0c84d0  mov r13,0x1824
0c84d4  mov r14,0x1822
0c84d8  calls 0x0989e8
0c84dc  mov 0xd080,r4
0c84e0  jmpr cc_UC,0x0c84ec
0c84e2  LAB_0c84e2: mov 0xd098,0xff1c
0c84e6  jmpr cc_UC,0x0c84ec
0c84e8  LAB_0c84e8: mov 0xd098,0xff1c
0c84ec  LAB_0c84ec: mov r12,0xd098
0c84f0  mov r13,0xd080
0c84f4  calls 0x0984b2
0c84f8  mov 0xd07e,r4
0c84fc  jmpr cc_UC,0x0c8518
0c84fe  LAB_0c84fe: mov 0xd098,0xff1c
0c8502  mov 0xd080,0xff1c
0c8506  mov 0xd07e,0xff1c
0c850a  jmpr cc_UC,0x0c8518
0c850c  LAB_0c850c: mov 0xd098,0xff1c
0c8510  mov 0xd080,0xff1c
0c8514  mov 0xd07e,0xff1c
0c8518  LAB_0c8518: movb RL4,0x2232
0c851c  cmpb RL4,#0x1
0c851e  jmpr cc_NE,0x0c856e
0c8520  mov r12,0xd056
0c8524  mov r13,0xd05c
0c8528  mov r14,0xd054
0c852c  calls 0x098794
0c8530  mov r9,r4
0c8532  cmp r9,0xd0d6
0c8536  jmpr cc_NC,0x0c8554
0c8538  mov r4,0xd0d6
0c853c  sub r4,r9
0c853e  mov r9,r4
0c8540  mov r12,0xd080
0c8544  mov r13,r9
0c8546  mov r14,#0x2000
0c854a  calls 0x098b66
0c854e  mov 0xd07a,r4
0c8552  jmpr cc_UC,0x0c85e4
0c8554  LAB_0c8554: sub r9,0xd0d6
0c8558  mov r12,0xd080
0c855c  mov r13,r9
0c855e  mov r14,#0x2000
0c8562  calls 0x098b66
0c8566  neg r4
0c8568  mov 0xd07a,r4
0c856c  jmpr cc_UC,0x0c85e4
0c856e  LAB_0c856e: mov 0xd07a,0xff1c
0c8572  jmpr cc_UC,0x0c85e4
0c8574  LAB_0c8574: movb RL4,0x2232
0c8578  cmpb RL4,#0x1
0c857a  jmpr cc_NE,0x0c8582
0c857c  mov 0xd080,0xff1c
0c8580  jmpr cc_UC,0x0c859a
0c8582  LAB_0c8582: mov r4,0xd080
0c8586  cmp r4,#0x0
0c8588  jmpr cc_EQ,0x0c859a
0c858a  mov r12,#0x0
0c858c  mov r13,r4
0c858e  mov r14,0x1b46
0c8592  calls 0x0989fc
0c8596  mov 0xd080,r4
0c859a  LAB_0c859a: mov r4,0xd098
0c859e  cmp r4,#0x0
0c85a0  jmpr cc_EQ,0x0c85b2
0c85a2  mov r12,#0x0
0c85a4  mov r13,r4
0c85a6  mov r14,0x1b46
0c85aa  calls 0x0989fc
0c85ae  mov 0xd098,r4
0c85b2  LAB_0c85b2: mov r12,0xd080
0c85b6  mov r13,0xd098
0c85ba  calls 0x0984b2
0c85be  mov 0xd07e,r4
0c85c2  movb RL4,0xe259
0c85c6  cmpb RL4,0xe258
0c85ca  jmpr cc_NE,0x0c85e4
0c85cc  mov 0xd07a,0xff1c
0c85d0  jmpr cc_UC,0x0c85e4
0c85d2  LAB_0c85d2: mov 0xd07a,0xff1c
0c85d6  jmpr cc_UC,0x0c85e4
0c85d8  LAB_0c85d8: mov 0xd098,0xff1c
0c85dc  mov 0xd080,0xff1c
0c85e0  mov 0xd07e,0xff1c
0c85e4  LAB_0c85e4: movb RL4,0xe259
0c85e8  movb 0xe258,RL4
0c85ec  mov r12,#0x746e
0c85f0  mov r13,0xd058
0c85f4  calls 0x098116
0c85f8  movbz r13,RL4
0c85fa  mov r12,0xc33e
0c85fe  calls 0x098e22
0c8602  mov 0xc340,r4
0c8606  mov r12,r4
0c8608  mov r13,0xd07e
0c860c  calls 0x0984b2
0c8610  mov r12,r4
0c8612  mov r13,0xd24a
0c8616  calls 0x098cfc
0c861a  mov r13,r4
0c861c  mov r12,0xd24a
0c8620  calls 0x0984de
0c8624  mov r9,r4
0c8626  mov r12,r9
0c8628  mov r13,0xc33a
0c862c  calls 0x0984de
0c8630  mov 0xd07c,r4
0c8634  mov r9,[r0+]
0c8636  rets
*/
