// lam_postcat_trim_core @ 0c5128  (668 bytes)

/* 668B post-cat PI/adaptive lambda bias controller: compares filtered downstream O2 [0xCE28+0xBC]
   vs target map 0x93308, trims 0xCE8A/0xCE96 via curves 0x93314..0x9335C */

void lam_postcat_trim_core(short param_1)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  ushort uVar5;
  short sVar6;
  ushort uVar7;
  undefined2 uVar8;
  undefined4 uVar9;
  
  uVar1 = *(ushort *)((uint3)(param_1 + 100U & 0x3fff) + 0xf0000);
  uVar7 = v_lam_sw_flags;
  if ((((uVar7 & 4) == 0) && (DAT_0f1b7c < uVar1)) ||
     ((uVar7 = v_lam_sw_flags, (uVar7 & 4) != 0 && (DAT_0f1b7e < uVar1)))) {
    uVar1 = v_lam_sw_flags;
    if ((uVar1 & 0x40) == 0) {
      *(undefined2 *)((uint3)(param_1 + 0xbcU & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(param_1 + 0xbaU & 0x3fff) + 0xf0000);
    }
    uVar1 = v_lam_sw_flags;
    v_lam_sw_flags = uVar1 | 0x40;
    uVar8 = lib_lerp_u16(*(undefined2 *)((uint3)(param_1 + 0xbcU & 0x3fff) + 0xf0000),
                         *(undefined2 *)((uint3)(param_1 + 0xbaU & 0x3fff) + 0xf0000),DAT_0f21ac);
    *(undefined2 *)((uint3)(param_1 + 0xbcU & 0x3fff) + 0xf0000) = uVar8;
    uVar1 = v_air_charge;
    *(undefined2 *)((uint3)(param_1 + 0x68U & 0x3fff) + 0xf0000) =
         *(undefined2 *)((uint3)(param_1 + 0x66U & 0x3fff) + 0xf0000);
    uVar3 = v_rpm_u8;
    uVar2 = v_air_charge._1_1_;
    sVar6 = lib_map2d_u16_x8y8(0x7308,uVar3,uVar2);
    *(short *)((uint3)(param_1 + 0x66U & 0x3fff) + 0xf0000) =
         sVar6 - *(short *)((uint3)(param_1 + 0xbcU & 0x3fff) + 0xf0000);
    uVar7 = v_lam_sw_flags;
    if (((uVar7 & 0x20) == 0) &&
       (*(short *)((uint3)(param_1 + 0x68U & 0x3fff) + 0xf0000) *
        *(short *)((uint3)(param_1 + 0x66U & 0x3fff) + 0xf0000) >> 0xf < 0)) {
      uVar7 = param_1 + 0x7a;
      *(char *)((uint3)(uVar7 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(uVar7 & 0x3fff) + 0xf0000) + '\x01';
      if (10 < *(byte *)((uint3)(uVar7 & 0x3fff) + 0xf0000)) {
        uVar5 = v_lam_sw_flags;
        v_lam_sw_flags = uVar5 | 0x20;
        *(undefined1 *)((uint3)(uVar7 & 0x3fff) + 0xf0000) = 0;
      }
    }
    if ((((DAT_0f1b9c < uVar1) && (uVar1 < DAT_0f1b9a)) && (bVar4 = v_rpm_u8, DAT_0f1cd9 < bVar4))
       && (bVar4 < DAT_0f1cd8)) {
      if (*(char *)((uint3)(param_1 + 0x151U & 0x3fff) + 0xf0000) == -1) {
        uVar7 = v_lam_flags_a;
        if ((uVar7 & 8) == 0) {
          uVar8 = lib_map1d_u16_x8(0x731c,*(undefined1 *)
                                           ((uint3)(param_1 + 0x150U & 0x3fff) + 0xf0000));
          *(undefined2 *)((uint3)(param_1 + 0x70U & 0x3fff) + 0xf0000) = uVar8;
        }
        else {
          uVar8 = lib_map1d_u16_x8(0x7324,*(undefined1 *)
                                           ((uint3)(param_1 + 0x150U & 0x3fff) + 0xf0000));
          *(undefined2 *)((uint3)(param_1 + 0x70U & 0x3fff) + 0xf0000) = uVar8;
        }
      }
      sVar6 = *(short *)((uint3)(param_1 + 0x66U & 0x3fff) + 0xf0000) + 0x3ff;
      uVar7 = v_lam_flags_a;
      if ((uVar7 & 8) == 0) {
        sVar6 = lib_map1d_u16_x16(0x732c,sVar6);
      }
      else {
        sVar6 = lib_map1d_u16_x16(0x7334,sVar6);
      }
      uVar8 = v_air_maf_pi_ref;
      uVar8 = lib_map1d_u16_x16(0x7314,uVar8);
      uVar8 = lib_mul_u16_shr16(uVar8,*(undefined2 *)((uint3)(param_1 + 0x70U & 0x3fff) + 0xf0000));
      uVar8 = lib_mul_s16_u16_shr16(sVar6 + -0x8000,uVar8);
      *(undefined2 *)((uint3)(param_1 + 0x6aU & 0x3fff) + 0xf0000) = uVar8;
    }
    else {
      *(undefined2 *)((uint3)(param_1 + 0x6aU & 0x3fff) + 0xf0000) = 0;
    }
    uVar2 = v_rpm_u8;
    uVar7 = lib_map1d_u16_x8(0x7344,uVar2);
    if (uVar7 < uVar1) {
      uVar2 = v_rpm_u8;
      uVar7 = lib_map1d_u16_x8(0x734c,uVar2);
      if ((uVar1 < uVar7) && (uVar1 = v_lam_sw_flags, (uVar1 & 2) != 0)) {
        uVar1 = v_lam_sw_flags;
        v_lam_sw_flags = uVar1 | 1;
        uVar8 = v_air_maf_pi_ref;
        uVar8 = lib_map1d_u16_x16(0x733c,uVar8);
        sVar6 = *(short *)((uint3)(param_1 + 0x66U & 0x3fff) + 0xf0000) + 0x3ff;
        uVar1 = v_lam_flags_a;
        if ((uVar1 & 8) == 0) {
          sVar6 = lib_map1d_u16_x16(0x7354,sVar6);
        }
        else {
          sVar6 = lib_map1d_u16_x16(0x735c,sVar6);
        }
        uVar9 = lib_mul_s16_u16_s32(sVar6 + -0x8000,uVar8);
        uVar9 = lib_add_sat_s32(*(undefined2 *)((uint3)(param_1 + 0x6cU & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(param_1 + 0x6eU & 0x3fff) + 0xf0000),
                                (short)uVar9,(short)((uint)uVar9 >> 0x10));
        *(short *)((uint3)(param_1 + 0x6eU & 0x3fff) + 0xf0000) = (short)((uint)uVar9 >> 0x10);
        *(short *)((uint3)(param_1 + 0x6cU & 0x3fff) + 0xf0000) = (short)uVar9;
        uVar8 = lib_clamp_s16(*(undefined2 *)((uint3)(param_1 + 0x6eU & 0x3fff) + 0xf0000),
                              DAT_0f1e2e,DAT_0f1e2c);
        *(undefined2 *)((uint3)(param_1 + 0x6eU & 0x3fff) + 0xf0000) = uVar8;
        uVar8 = lib_lerp_s16(*(undefined2 *)((uint3)(param_1 + 0x62U & 0x3fff) + 0xf0000),
                             *(undefined2 *)((uint3)(param_1 + 0x6eU & 0x3fff) + 0xf0000),DAT_0f18ce
                            );
        *(undefined2 *)((uint3)(param_1 + 0x62U & 0x3fff) + 0xf0000) = uVar8;
        return;
      }
    }
    uVar1 = v_lam_sw_flags;
    v_lam_sw_flags = uVar1 & 0xfffe;
  }
  else {
    uVar8 = v_air_maf_pi_ref;
    uVar8 = lib_mul_u16_shr16(uVar8,0x7ff);
    uVar8 = lib_add_sat_u16(uVar1,uVar8);
    *(undefined2 *)((uint3)(param_1 + 100U & 0x3fff) + 0xf0000) = uVar8;
  }
  return;
}


/* ---- disassembly ----
0c5128  mov [-r0],r12
0c512a  mov [-r0],r9
0c512c  mov [-r0],r8
0c512e  mov [-r0],r7
0c5130  mov [-r0],r6
0c5132  mov r4,r12
0c5134  add r4,#0x64
0c5138  mov r7,[r4]
0c513a  jb 0xfdb2.0x2,0x0c5144
0c513e  cmp r7,0x1b7c
0c5142  jmpr cc_UGT,0x0c5154
0c5144  LAB_0c5144: jb 0xfdb2.0x2,0x0c514c
0c5148  jmpa cc_UC,0x0c539c
0c514c  LAB_0c514c: cmp r7,0x1b7e
0c5150  jmpa cc_ULE,0x0c539c
0c5154  LAB_0c5154: jb 0xfdb2.0x6,0x0c5164
0c5158  mov r4,[r0+#0x8]
0c515c  mov r5,[r4+#0xba]
0c5160  mov [r4+#0xbc],r5
0c5164  LAB_0c5164: bset 0xfdb2.0x6
0c5166  mov r4,[r0+#0x8]
0c516a  add r4,#0xbc
0c516e  mov r12,[r4]
0c5170  mov r4,[r0+#0x8]
0c5174  mov r13,[r4+#0xba]
0c5178  mov r14,0x21ac
0c517c  calls 0x098580
0c5180  mov r5,[r0+#0x8]
0c5184  add r5,#0xbc
0c5188  mov [r5],r4
0c518a  mov r8,0xd046
0c518e  mov r4,[r0+#0x8]
0c5192  add r4,#0x66
0c5196  mov r5,[r0+#0x8]
0c519a  add r5,#0x68
0c519e  mov [r5],[r4]
0c51a0  mov r12,#0x7308
0c51a4  movbz r13,0xe2c0
0c51a8  movbz r14,0xd047
0c51ac  calls 0x097e3e
0c51b0  mov r5,[r0+#0x8]
0c51b4  mov r2,[r5+#0xbc]
0c51b8  sub r4,r2
0c51ba  mov [r5+#0x66],r4
0c51be  jb 0xfdb2.0x5,0x0c51fa
0c51c2  mov r4,[r0+#0x8]
0c51c6  mov r5,[r4+#0x68]
0c51ca  mov r2,[r4+#0x66]
0c51ce  mul r5,r2
0c51d0  mov r5,0xfe0e
0c51d4  mov r10,r5
0c51d6  mov r11,r10
0c51d8  ashr r11,#0xf
0c51da  sub r10,#0x0
0c51dc  subc r11,#0x0
0c51de  jmpr cc_SGE,0x0c51fa
0c51e0  mov r1,r4
0c51e2  add r1,#0x7a
0c51e6  movb RL4,[r1]
0c51e8  addb RL4,#0x1
0c51ea  movb [r1],RL4
0c51ec  movb RL4,[r1]
0c51ee  cmpb RL4,#0xa
0c51f2  jmpr cc_ULE,0x0c51fa
0c51f4  bset 0xfdb2.0x5
0c51f6  movb RL4,#0x0
0c51f8  movb [r1],RL4
0c51fa  LAB_0c51fa: cmp r8,0x1b9c
0c51fe  jmpr cc_ULE,0x0c52b8
0c5200  cmp r8,0x1b9a
0c5204  jmpr cc_NC,0x0c52b8
0c5206  movb RL4,0xe2c0
0c520a  cmpb RL4,0x1cd9
0c520e  jmpr cc_ULE,0x0c52b8
0c5210  cmpb RL4,0x1cd8
0c5214  jmpr cc_NC,0x0c52b8
0c5216  mov r4,[r0+#0x8]
0c521a  movb RL5,[r4+#0x151]
0c521e  cmpb RL5,#0xff
0c5222  jmpr cc_NE,0x0c525a
0c5224  jb 0xfd4a.0x3,0x0c5240
0c5228  mov r12,#0x731c
0c522c  movb RL5,[r4+#0x150]
0c5230  movbz r13,RL5
0c5232  calls 0x09808a
0c5236  mov r5,[r0+#0x8]
0c523a  mov [r5+#0x70],r4
0c523e  jmpr cc_UC,0x0c525a
0c5240  LAB_0c5240: mov r12,#0x7324
0c5244  mov r4,[r0+#0x8]
0c5248  movb RL5,[r4+#0x150]
0c524c  movbz r13,RL5
0c524e  calls 0x09808a
0c5252  mov r5,[r0+#0x8]
0c5256  mov [r5+#0x70],r4
0c525a  LAB_0c525a: mov r4,[r0+#0x8]
0c525e  mov r9,[r4+#0x66]
0c5262  add r9,#0x3ff
0c5266  jb 0xfd4a.0x3,0x0c527c
0c526a  mov r12,#0x732c
0c526e  mov r13,r9
0c5270  calls 0x097dbc
0c5274  mov r6,r4
0c5276  sub r6,#0x8000
0c527a  jmpr cc_UC,0x0c528c
0c527c  LAB_0c527c: mov r12,#0x7334
0c5280  mov r13,r9
0c5282  calls 0x097dbc
0c5286  mov r6,r4
0c5288  sub r6,#0x8000
0c528c  LAB_0c528c: mov r12,#0x7314
0c5290  mov r13,0xd0da
0c5294  calls 0x097dbc
0c5298  mov r12,r4
0c529a  mov r4,[r0+#0x8]
0c529e  mov r13,[r4+#0x70]
0c52a2  calls 0x098c20
0c52a6  mov r13,r4
0c52a8  mov r12,r6
0c52aa  calls 0x098cfc
0c52ae  mov r5,[r0+#0x8]
0c52b2  mov [r5+#0x6a],r4
0c52b6  jmpr cc_UC,0x0c52c2
0c52b8  LAB_0c52b8: mov r4,#0x0
0c52ba  mov r5,[r0+#0x8]
0c52be  mov [r5+#0x6a],r4
0c52c2  LAB_0c52c2: mov r12,#0x7344
0c52c6  movbz r13,0xe2c0
0c52ca  calls 0x09808a
0c52ce  cmp r4,r8
0c52d0  jmpr cc_NC,0x0c5398
0c52d2  mov r12,#0x734c
0c52d6  movbz r13,0xe2c0
0c52da  calls 0x09808a
0c52de  cmp r4,r8
0c52e0  jmpr cc_ULE,0x0c5398
0c52e2  jnb 0xfdb2.0x1,0x0c5398
0c52e6  bset 0xfdb2.0x0
0c52e8  mov r12,#0x733c
0c52ec  mov r13,0xd0da
0c52f0  calls 0x097dbc
0c52f4  mov r7,r4
0c52f6  mov r4,[r0+#0x8]
0c52fa  mov r9,[r4+#0x66]
0c52fe  add r9,#0x3ff
0c5302  jb 0xfd4a.0x3,0x0c5318
0c5306  mov r12,#0x7354
0c530a  mov r13,r9
0c530c  calls 0x097dbc
0c5310  mov r6,r4
0c5312  sub r6,#0x8000
0c5316  jmpr cc_UC,0x0c5328
0c5318  LAB_0c5318: mov r12,#0x735c
0c531c  mov r13,r9
0c531e  calls 0x097dbc
0c5322  mov r6,r4
0c5324  sub r6,#0x8000
0c5328  LAB_0c5328: mov r12,r6
0c532a  mov r13,r7
0c532c  calls 0x098bfa
0c5330  mov r14,r4
0c5332  mov r15,r5
0c5334  mov r4,[r0+#0x8]
0c5338  add r4,#0x6c
0c533c  mov r12,[r4+]
0c533e  mov r13,[r4]
0c5340  calls 0x098480
0c5344  mov r2,[r0+#0x8]
0c5348  add r2,#0x6c
0c534c  mov [r2+#0x2],r5
0c5350  mov [r2],r4
0c5352  mov r4,[r0+#0x8]
0c5356  add r4,#0x6e
0c535a  mov r12,[r4]
0c535c  mov r13,0x1e2e
0c5360  mov r14,0x1e2c
0c5364  calls 0x0989e8
0c5368  mov r5,[r0+#0x8]
0c536c  add r5,#0x6e
0c5370  mov [r5],r4
0c5372  mov r4,[r0+#0x8]
0c5376  add r4,#0x62
0c537a  mov r12,[r4]
0c537c  mov r4,[r0+#0x8]
0c5380  mov r13,[r4+#0x6e]
0c5384  mov r14,0x18ce
0c5388  calls 0x0985e2
0c538c  mov r5,[r0+#0x8]
0c5390  add r5,#0x62
0c5394  mov [r5],r4
0c5396  jmpr cc_UC,0x0c53b8
0c5398  LAB_0c5398: bclr 0xfdb2.0x0
0c539a  jmpr cc_UC,0x0c53b8
0c539c  LAB_0c539c: mov r12,0xd0da
0c53a0  mov r13,#0x7ff
0c53a4  calls 0x098c20
0c53a8  mov r13,r4
0c53aa  mov r12,r7
0c53ac  calls 0x09854e
0c53b0  mov r5,[r0+#0x8]
0c53b4  mov [r5+#0x64],r4
0c53b8  LAB_0c53b8: mov r6,[r0+]
0c53ba  mov r7,[r0+]
0c53bc  mov r8,[r0+]
0c53be  mov r9,[r0+]
0c53c0  add r0,#0x2
0c53c2  ret
*/
