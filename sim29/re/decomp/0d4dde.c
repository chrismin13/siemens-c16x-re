// cool_oil_temp_model_1s @ 0d4dde  (664 bytes)

/* 1 s (task 0x33 0d2a58) engine oil temperature thermal model: 16-sample ECT delay ring
   0xE32B..0xE33B, steady-state & heat-transfer maps 93956..93996 -> modelled oil temp 0xE328/0xE329
    */

void cool_oil_temp_model_1s(void)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  ushort uVar5;
  undefined1 uVar6;
  byte bVar7;
  short sVar8;
  undefined2 uVar9;
  undefined2 uVar10;
  undefined2 uVar11;
  
  uVar5 = DAT_00fdaa;
  if ((uVar5 & 0x1000) != 0) {
    bVar2 = v_ect;
    if (bVar2 < DAT_0f1f71) {
      sVar8 = lib_mul_u16_u8_shr7_sat(bVar2,0xc0);
      uVar6 = lib_sub_sat_u8(sVar8 + 1U >> 1 & 0xff,8);
      uVar5 = DAT_00fd78;
      if ((uVar5 & 0x20) == 0) {
        DAT_00e33b = uVar6;
        DAT_00d2e6 = 0;
        DAT_00d2e8 = 0;
        uVar5 = DAT_00fd78;
        DAT_00fd78 = uVar5 | 0x20;
        DAT_00e33a = uVar6;
        DAT_00e339 = uVar6;
        DAT_00e338 = uVar6;
        DAT_00e337 = uVar6;
        DAT_00e336 = uVar6;
        DAT_00e335 = uVar6;
        DAT_00e334 = uVar6;
        DAT_00e333 = uVar6;
        DAT_00e332 = uVar6;
        DAT_00e331 = uVar6;
        DAT_00e330 = uVar6;
        DAT_00e32f = uVar6;
        DAT_00e32e = uVar6;
        DAT_00e32d = uVar6;
        DAT_00e32c = uVar6;
        DAT_00e32b = uVar6;
      }
      else {
        bVar2 = DAT_00e32a;
        (&DAT_00e32b)[bVar2] = uVar6;
        DAT_00e33b = uVar6;
        bVar2 = DAT_00e32a;
        sVar8 = lib_sub_u16_sat_s16(uVar6,(&DAT_00e32b)[bVar2 + 1 & 0xf]);
        uVar6 = v_ect;
        uVar10 = lib_map1d_u16_x8(0x796e,uVar6);
        uVar9 = DAT_00d2f4;
        uVar9 = lib_sub_sat_s16(sVar8 << 8,uVar9);
        uVar10 = lib_mul_s16_u16_shr16(uVar9,uVar10);
        uVar9 = DAT_00d2f4;
        uVar9 = lib_add_sat_s16(uVar9,uVar10);
        DAT_00d2e8 = uVar9;
        uVar9 = lib_clamp_s16(uVar9,(ushort)DAT_0f201e * -0x100,(ushort)DAT_0f201e << 8);
        DAT_00d2e6 = uVar9;
      }
      cVar4 = DAT_00e32a;
      DAT_00e32a = cVar4 + 1U & 0xf;
      uVar9 = DAT_00d2e8;
      DAT_00d2f4 = uVar9;
      bVar2 = DAT_00e33b;
      DAT_00d2de = (ushort)bVar2 << 8;
      uVar9 = DAT_00d2e6;
      DAT_00d2e2 = uVar9;
    }
    else {
      uVar5 = DAT_00fd78;
      if ((uVar5 & 0x10) == 0) {
        uVar9 = DAT_00d2da;
        DAT_00d2e0 = uVar9;
        uVar5 = DAT_00fd78;
        DAT_00fd78 = uVar5 | 0x10;
      }
      else {
        uVar1 = v_rpm_u8;
        uVar6 = v_air_charge._1_1_;
        sVar8 = lib_map2d_u8_x8y8(0x7956,uVar1,uVar6);
        uVar9 = DAT_00d2dc;
        uVar9 = lib_sub_u16_sat_s16(sVar8 << 8,uVar9);
        uVar10 = lib_mul_s16_u16_shr16(uVar9,DAT_0f202e);
        uVar9 = DAT_00d2dc;
        uVar9 = lib_add_u16_s16_sat_u16(uVar9,uVar10);
        DAT_00d2e0 = uVar9;
      }
      uVar9 = DAT_00d2e0;
      DAT_00d2de = uVar9;
      DAT_00d2e2 = 0;
    }
    bVar2 = v_ect;
    if ((bVar2 < DAT_0f1f70) || (bVar2 = v_iat, bVar2 < DAT_0f2015)) {
      DAT_00d2e4 = 0;
    }
    else {
      uVar9 = v_eng_run_time_100ms;
      uVar9 = lib_map1d_u16_x16(0x7996,uVar9);
      sVar8 = DAT_00d2e2;
      uVar6 = v_rpm_u8;
      sVar8 = lib_map2d_u16_x16y8(0x798a,sVar8 + -0x8000,uVar6);
      uVar9 = lib_mul_s16_u16_shr16(sVar8 + -0x8000,uVar9);
      DAT_00d2e4 = uVar9;
    }
    uVar10 = DAT_00d2de;
    uVar9 = DAT_00d2dc;
    uVar11 = lib_sub_u16_sat_s16(uVar10,uVar9);
    uVar9 = DAT_00d2e2;
    uVar10 = DAT_00d2e4;
    uVar9 = lib_add_sat_s16(uVar9,uVar10);
    uVar9 = lib_add_sat_s16(uVar11,uVar9);
    DAT_00d2ea = uVar9;
    uVar9 = lib_mul_s16_u16_shr16(uVar9,DAT_0f202c);
    DAT_00d2ec = uVar9;
    uVar1 = v_vss_kmh;
    uVar6 = v_iat;
    uVar10 = lib_map2d_u16_x8y8(0x7962,uVar1,uVar6);
    uVar9 = DAT_00d2ec;
    uVar9 = lib_mul_s16_u16_shr16(uVar9,uVar10);
    DAT_00d2ee = uVar9;
    uVar6 = v_ect;
    uVar10 = lib_map1d_u16_x8(0x796e,uVar6);
    uVar9 = DAT_00d2ee;
    uVar10 = lib_mul_s16_u16_shr16(uVar9,uVar10);
    uVar6 = v_rpm_u8;
    uVar11 = lib_map1d_u16_x8(0x7976,uVar6);
    uVar9 = DAT_00d2ee;
    uVar9 = lib_mul_s16_u16_shr16(uVar9,uVar11);
    uVar9 = lib_add_sat_s16(uVar10,uVar9);
    DAT_00d2f0 = uVar9;
    uVar9 = v_eng_run_time_100ms;
    uVar6 = v_ect;
    uVar10 = lib_map2d_u16_x16y8(0x797e,uVar9,uVar6);
    uVar9 = DAT_00d2f0;
    uVar10 = lib_mul_s16_u16_shr16(uVar9,uVar10);
    DAT_00d2f2 = uVar10;
    uVar9 = DAT_00d2dc;
    uVar9 = lib_add_u16_s16_sat_u16(uVar9,uVar10);
    DAT_00d2da = uVar9;
    bVar7 = (byte)((ushort)uVar9 >> 8);
    v_oil_temp_model = bVar7;
    bVar2 = DAT_00e329;
    bVar3 = DAT_00e329;
    if (bVar7 != bVar3 && bVar2 <= bVar7) {
      DAT_00e329 = bVar7;
    }
    uVar9 = DAT_00d2da;
    DAT_00d2dc = uVar9;
  }
  return;
}


/* ---- disassembly ----
0d4dde  mov [-r0],r9
0d4de0  mov [-r0],r8
0d4de2  mov [-r0],r7
0d4de4  mov [-r0],r6
0d4de6  jb 0xfdaa.0xc,0x0d4dee
0d4dea  jmpa cc_UC,0x0d506c
0d4dee  LAB_0d4dee: movb RL4,0xe30e
0d4df2  cmpb RL4,0x1f71
0d4df6  jmpa cc_NC,0x0d4f00
0d4dfa  movbz r12,RL4
0d4dfc  mov r13,#0xc0
0d4e00  calls 0x098e08
0d4e04  add r4,#0x1
0d4e06  shr r4,#0x1
0d4e08  movbz r12,RL4
0d4e0a  mov r13,#0x8
0d4e0c  calls 0x099064
0d4e10  movb RL6,RL4
0d4e12  jb 0xfd78.0x5,0x0d4e68
0d4e16  movb 0xe33b,RL6
0d4e1a  mov 0xd2e6,0xff1c
0d4e1e  mov 0xd2e8,0xff1c
0d4e22  bset 0xfd78.0x5
0d4e24  movb 0xe33a,RL6
0d4e28  movb RL4,RL6
0d4e2a  movb 0xe339,RL4
0d4e2e  movb 0xe338,RL4
0d4e32  movb 0xe337,RL4
0d4e36  movb 0xe336,RL4
0d4e3a  movb 0xe335,RL4
0d4e3e  movb 0xe334,RL4
0d4e42  movb 0xe333,RL4
0d4e46  movb 0xe332,RL4
0d4e4a  movb 0xe331,RL4
0d4e4e  movb 0xe330,RL4
0d4e52  movb 0xe32f,RL4
0d4e56  movb 0xe32e,RL4
0d4e5a  movb 0xe32d,RL4
0d4e5e  movb 0xe32c,RL4
0d4e62  movb 0xe32b,RL4
0d4e66  jmpr cc_UC,0x0d4ed6
0d4e68  LAB_0d4e68: movbz r4,0xe32a
0d4e6c  movb [r4+#0xe32b],RL6
0d4e70  movb RL4,RL6
0d4e72  movb 0xe33b,RL4
0d4e76  movbz r12,RL4
0d4e78  movbz r4,0xe32a
0d4e7c  add r4,#0x1
0d4e7e  and r4,#0xf
0d4e82  movb RL5,[r4+#0xe32b]
0d4e86  movbz r13,RL5
0d4e88  calls 0x098ffa
0d4e8c  mov r7,r4
0d4e8e  shl r7,#0x8
0d4e90  mov r12,#0x796e
0d4e94  movbz r13,0xe30e
0d4e98  calls 0x09808a
0d4e9c  mov [-r0],r4
0d4e9e  mov r12,r7
0d4ea0  mov r13,0xd2f4
0d4ea4  calls 0x09904a
0d4ea8  mov r12,r4
0d4eaa  mov r13,[r0+]
0d4eac  calls 0x098cfc
0d4eb0  mov r13,r4
0d4eb2  mov r12,0xd2f4
0d4eb6  calls 0x0984b2
0d4eba  mov 0xd2e8,r4
0d4ebe  mov r12,r4
0d4ec0  movbz r13,0x201e
0d4ec4  neg r13
0d4ec6  shl r13,#0x8
0d4ec8  movbz r14,0x201e
0d4ecc  shl r14,#0x8
0d4ece  calls 0x0989e8
0d4ed2  mov 0xd2e6,r4
0d4ed6  LAB_0d4ed6: movb RL4,0xe32a
0d4eda  addb RL4,#0x1
0d4edc  andb RL4,#0xf
0d4ee0  movb 0xe32a,RL4
0d4ee4  mov r4,0xd2e8
0d4ee8  mov 0xd2f4,r4
0d4eec  movbz r5,0xe33b
0d4ef0  shl r5,#0x8
0d4ef2  mov 0xd2de,r5
0d4ef6  mov r2,0xd2e6
0d4efa  mov 0xd2e2,r2
0d4efe  jmpr cc_UC,0x0d4f50
0d4f00  LAB_0d4f00: jb 0xfd78.0x4,0x0d4f10
0d4f04  mov r4,0xd2da
0d4f08  mov 0xd2e0,r4
0d4f0c  bset 0xfd78.0x4
0d4f0e  jmpr cc_UC,0x0d4f44
0d4f10  LAB_0d4f10: mov r12,#0x7956
0d4f14  movbz r13,0xe2c0
0d4f18  movbz r14,0xd047
0d4f1c  calls 0x0978a6
0d4f20  movbz r12,RL4
0d4f22  shl r12,#0x8
0d4f24  mov r13,0xd2dc
0d4f28  calls 0x098ffa
0d4f2c  mov r12,r4
0d4f2e  mov r13,0x202e
0d4f32  calls 0x098cfc
0d4f36  mov r13,r4
0d4f38  mov r12,0xd2dc
0d4f3c  calls 0x0984de
0d4f40  mov 0xd2e0,r4
0d4f44  LAB_0d4f44: mov r4,0xd2e0
0d4f48  mov 0xd2de,r4
0d4f4c  mov 0xd2e2,0xff1c
0d4f50  LAB_0d4f50: movb RL4,0xe30e
0d4f54  cmpb RL4,0x1f70
0d4f58  jmpr cc_C,0x0d4f98
0d4f5a  movb RL5,0xe311
0d4f5e  cmpb RL5,0x2015
0d4f62  jmpr cc_C,0x0d4f98
0d4f64  mov r12,#0x7996
0d4f68  mov r13,0xc92a
0d4f6c  calls 0x097dbc
0d4f70  mov [-r0],r4
0d4f72  mov r12,#0x798a
0d4f76  mov r13,0xd2e2
0d4f7a  add r13,#0x8000
0d4f7e  movbz r14,0xe2c0
0d4f82  calls 0x097c9a
0d4f86  mov r12,r4
0d4f88  add r12,#0x8000
0d4f8c  mov r13,[r0+]
0d4f8e  calls 0x098cfc
0d4f92  mov 0xd2e4,r4
0d4f96  jmpr cc_UC,0x0d4f9c
0d4f98  LAB_0d4f98: mov 0xd2e4,0xff1c
0d4f9c  LAB_0d4f9c: mov r12,0xd2de
0d4fa0  mov r13,0xd2dc
0d4fa4  calls 0x098ffa
0d4fa8  mov r8,r4
0d4faa  mov r12,0xd2e2
0d4fae  mov r13,0xd2e4
0d4fb2  calls 0x0984b2
0d4fb6  mov r13,r4
0d4fb8  mov r12,r8
0d4fba  calls 0x0984b2
0d4fbe  mov 0xd2ea,r4
0d4fc2  mov r12,r4
0d4fc4  mov r13,0x202c
0d4fc8  calls 0x098cfc
0d4fcc  mov 0xd2ec,r4
0d4fd0  mov r12,#0x7962
0d4fd4  movbz r13,0xe39e
0d4fd8  movbz r14,0xe311
0d4fdc  calls 0x097e3e
0d4fe0  mov r13,r4
0d4fe2  mov r12,0xd2ec
0d4fe6  calls 0x098cfc
0d4fea  mov 0xd2ee,r4
0d4fee  mov r12,#0x796e
0d4ff2  movbz r13,0xe30e
0d4ff6  calls 0x09808a
0d4ffa  mov r13,r4
0d4ffc  mov r12,0xd2ee
0d5000  calls 0x098cfc
0d5004  mov r9,r4
0d5006  mov r12,#0x7976
0d500a  movbz r13,0xe2c0
0d500e  calls 0x09808a
0d5012  mov r13,r4
0d5014  mov r12,0xd2ee
0d5018  calls 0x098cfc
0d501c  mov r13,r4
0d501e  mov r12,r9
0d5020  calls 0x0984b2
0d5024  mov 0xd2f0,r4
0d5028  mov r12,#0x797e
0d502c  mov r13,0xc92a
0d5030  movbz r14,0xe30e
0d5034  calls 0x097c9a
0d5038  mov r13,r4
0d503a  mov r12,0xd2f0
0d503e  calls 0x098cfc
0d5042  mov 0xd2f2,r4
0d5046  mov r12,0xd2dc
0d504a  mov r13,r4
0d504c  calls 0x0984de
0d5050  mov 0xd2da,r4
0d5054  shr r4,#0x8
0d5056  movb 0xe328,RL4
0d505a  cmpb RL4,0xe329
0d505e  jmpr cc_ULE,0x0d5064
0d5060  movb 0xe329,RL4
0d5064  LAB_0d5064: mov r4,0xd2da
0d5068  mov 0xd2dc,r4
0d506c  LAB_0d506c: mov r6,[r0+]
0d506e  mov r7,[r0+]
0d5070  mov r8,[r0+]
0d5072  mov r9,[r0+]
0d5074  rets
*/
