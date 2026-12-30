// evap_biquad_filt_100ms @ 0a97ea  (380 bytes)

/* 100 ms (task 0x32 0d2a3e): 2nd-order digital biquad transport filter (coeff from 0xFCCFA) + PT1
   (0xF1BBE/0xF1A4C) on manifold total air 0xC9E0 -> 0xC996 and purge vapor flow 0xC992 -> 0xC998 */

void evap_biquad_filt_100ms(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  short sVar8;
  
  uVar4 = v_air_cyl_flow;
  lib_axis_set_a_u16(0x1084,0x3d,uVar4);
  uVar1 = lib_split1d_u16(0xcfa,0x3f);
  sVar2 = lib_muldiv_u16_rnd_sat(uVar1 >> 1,uVar1 >> 1,0xc000);
  sVar8 = (uVar1 >> 6) + sVar2 + 0x10;
  uVar3 = lib_div_shl16_rnd_sat((sVar2 + 0x10) - (uVar1 >> 6),sVar8);
  uVar4 = lib_sub_u16_sat_s16(0x10,sVar2);
  uVar5 = lib_div_s16_u16_rnd_l(uVar4,sVar8 * 2);
  uVar4 = DAT_00c9e0;
  uVar7 = DAT_00c9e4;
  uVar4 = lib_sub_u16_sat_s16(uVar4,uVar7);
  uVar6 = lib_mul_s16_u16_shr16(uVar4,uVar3);
  uVar7 = DAT_00c9e6;
  uVar4 = DAT_00c9e2;
  uVar4 = lib_sub_u16_sat_s16(uVar7,uVar4);
  uVar7 = lib_mul_q14_sat(uVar4,uVar5);
  uVar4 = DAT_00c9e2;
  DAT_00c9e4 = uVar4;
  uVar7 = lib_add_sat_s16(uVar6,uVar7);
  uVar4 = DAT_00c9e8;
  uVar4 = lib_add_u16_s16_sat_u16(uVar4,uVar7);
  DAT_00c9e2 = uVar4;
  uVar4 = DAT_00c9e6;
  DAT_00c9e8 = uVar4;
  uVar4 = DAT_00c9e0;
  DAT_00c9e6 = uVar4;
  uVar1 = DAT_00c990;
  sVar8 = v_air_thr_flow;
  DAT_00c9e0 = (uVar1 >> 8) + sVar8;
  uVar4 = v_evap_flow_raw;
  uVar7 = DAT_00c9ea;
  uVar4 = lib_sub_u16_sat_s16(uVar4,uVar7);
  sVar8 = lib_mul_s16_u16_shr16(uVar4,uVar3);
  uVar7 = DAT_00c9ec;
  uVar4 = DAT_00c99a;
  uVar4 = lib_sub_u16_sat_s16(uVar7,uVar4);
  sVar2 = lib_mul_q14_sat(uVar4,uVar5);
  uVar4 = DAT_00c99a;
  DAT_00c9ea = uVar4;
  uVar1 = DAT_00c9ee;
  uVar1 = lib_add_u16_s16_sat_u16(uVar1 >> 1,(sVar8 >> 1) + (sVar2 >> 1));
  DAT_00c99a = uVar1;
  if (uVar1 < 0x8000) {
    sVar8 = DAT_00c99a;
    DAT_00c99a = sVar8 << 1;
  }
  else {
    DAT_00c99a = 0xffff;
  }
  uVar4 = DAT_00c9ec;
  DAT_00c9ee = uVar4;
  uVar4 = v_evap_flow_raw;
  DAT_00c9ec = uVar4;
  uVar4 = v_evap_air_biquad;
  uVar7 = DAT_00c9e2;
  uVar4 = lib_lerp_u16(uVar4,uVar7,DAT_0f1bbe);
  v_evap_air_biquad = uVar4;
  uVar4 = v_evap_vap_biquad;
  uVar7 = DAT_00c99a;
  uVar4 = lib_lerp_u16(uVar4,uVar7,DAT_0f1a4c);
  v_evap_vap_biquad = uVar4;
  return;
}


/* ---- disassembly ----
0a97ea  mov [-r0],r9
0a97ec  mov [-r0],r8
0a97ee  mov [-r0],r7
0a97f0  mov [-r0],r6
0a97f2  sub r0,#0x2
0a97f4  mov r12,#0x1084
0a97f8  mov r13,#0x3d
0a97fc  mov r14,0xd04a
0a9800  calls 0x09749e
0a9804  mov r12,#0xcfa
0a9808  mov r13,#0x3f
0a980c  calls 0x0975b4
0a9810  mov r9,r4
0a9812  mov r12,r9
0a9814  shr r12,#0x1
0a9816  mov r13,r9
0a9818  shr r13,#0x1
0a981a  mov r14,#0xc000
0a981e  calls 0x098794
0a9822  mov r8,r4
0a9824  mov r6,r9
0a9826  shr r6,#0x6
0a9828  add r6,r8
0a982a  add r6,#0x10
0a982e  mov r12,#0x10
0a9832  add r12,r8
0a9834  mov r4,r9
0a9836  shr r4,#0x6
0a9838  sub r12,r4
0a983a  mov r13,r6
0a983c  calls 0x098770
0a9840  mov r9,r4
0a9842  mov r12,#0x10
0a9846  mov r13,r8
0a9848  calls 0x098ffa
0a984c  mov r12,r4
0a984e  mov r13,r6
0a9850  shl r13,#0x1
0a9852  calls 0x0986d2
0a9856  mov [r0],r4
0a9858  mov r12,0xc9e0
0a985c  mov r13,0xc9e4
0a9860  calls 0x098ffa
0a9864  mov r12,r4
0a9866  mov r13,r9
0a9868  calls 0x098cfc
0a986c  mov r8,r4
0a986e  mov r12,0xc9e6
0a9872  mov r13,0xc9e2
0a9876  calls 0x098ffa
0a987a  mov r12,r4
0a987c  mov r13,[r0]
0a987e  calls 0x098b44
0a9882  mov r7,r4
0a9884  mov r4,0xc9e2
0a9888  mov 0xc9e4,r4
0a988c  mov r12,r8
0a988e  mov r13,r7
0a9890  calls 0x0984b2
0a9894  mov r13,r4
0a9896  mov r12,0xc9e8
0a989a  calls 0x0984de
0a989e  mov 0xc9e2,r4
0a98a2  mov r5,0xc9e6
0a98a6  mov 0xc9e8,r5
0a98aa  mov r2,0xc9e0
0a98ae  mov 0xc9e6,r2
0a98b2  mov r3,0xc990
0a98b6  shr r3,#0x8
0a98b8  add r3,0xd048
0a98bc  mov 0xc9e0,r3
0a98c0  mov r12,0xc992
0a98c4  mov r13,0xc9ea
0a98c8  calls 0x098ffa
0a98cc  mov r12,r4
0a98ce  mov r13,r9
0a98d0  calls 0x098cfc
0a98d4  mov r8,r4
0a98d6  mov r12,0xc9ec
0a98da  mov r13,0xc99a
0a98de  calls 0x098ffa
0a98e2  mov r12,r4
0a98e4  mov r13,[r0]
0a98e6  calls 0x098b44
0a98ea  mov r7,r4
0a98ec  mov r4,0xc99a
0a98f0  mov 0xc9ea,r4
0a98f4  mov r12,0xc9ee
0a98f8  shr r12,#0x1
0a98fa  mov r13,r8
0a98fc  ashr r13,#0x1
0a98fe  mov r5,r7
0a9900  ashr r5,#0x1
0a9902  add r13,r5
0a9904  calls 0x0984de
0a9908  mov 0xc99a,r4
0a990c  cmp r4,#0x8000
0a9910  jmpr cc_C,0x0a9918
0a9912  mov 0xc99a,0xff1e
0a9916  jmpr cc_UC,0x0a9922
0a9918  LAB_0a9918: mov r4,0xc99a
0a991c  shl r4,#0x1
0a991e  mov 0xc99a,r4
0a9922  LAB_0a9922: mov r4,0xc9ec
0a9926  mov 0xc9ee,r4
0a992a  mov r5,0xc992
0a992e  mov 0xc9ec,r5
0a9932  mov r12,0xc996
0a9936  mov r13,0xc9e2
0a993a  mov r14,0x1bbe
0a993e  calls 0x098580
0a9942  mov 0xc996,r4
0a9946  mov r12,0xc998
0a994a  mov r13,0xc99a
0a994e  mov r14,0x1a4c
0a9952  calls 0x098580
0a9956  mov 0xc998,r4
0a995a  add r0,#0x2
0a995c  mov r6,[r0+]
0a995e  mov r7,[r0+]
0a9960  mov r8,[r0+]
0a9962  mov r9,[r0+]
0a9964  rets
*/
