// lam_pi_period_adapt_lean @ 0c3c82  (266 bytes)

/* Adapt lean-half switching period trim 0xC32A vs target 0xE242 using 8x8 gain map 0x93258
   (0xFD3FE) */

void lam_pi_period_adapt_lean(short param_1)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined2 uVar6;
  short sVar7;
  undefined2 uVar8;
  
  *(undefined1 *)((uint3)(param_1 + 0x59U & 0x3fff) + 0xf0000) =
       *(undefined1 *)((uint3)(param_1 + 0x86U & 0x3fff) + 0xf0000);
  uVar4 = lib_sub_sat_u8(*(undefined1 *)((uint3)(param_1 + 0x58U & 0x3fff) + 0xf0000),
                         *(ushort *)((uint3)(param_1 + 0x3aU & 0x3fff) + 0xf0000) >> 9);
  uVar1 = param_1 + 0x53;
  *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar4;
  uVar4 = lib_lerp_u16(*(undefined1 *)((uint3)(param_1 + 0x55U & 0x3fff) + 0xf0000),
                       *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000),(ushort)DAT_0f1e88 << 8);
  *(undefined1 *)((uint3)(param_1 + 0x55U & 0x3fff) + 0xf0000) = uVar4;
  uVar2 = v_lam_adapt_flags;
  if ((uVar2 & 0x400) != 0) {
    bVar5 = lib_absdiff_u8(*(undefined1 *)((uint3)(param_1 + 0x55U & 0x3fff) + 0xf0000),
                           *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000));
    if (DAT_0f1e89 < bVar5) {
      *(undefined1 *)((uint3)(param_1 + 0x5bU & 0x3fff) + 0xf0000) = DAT_0f1b22;
    }
    else {
      uVar2 = param_1 + 0x5b;
      if (*(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000) != '\0') {
        *(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000) + -1;
      }
    }
    if (*(char *)((uint3)(param_1 + 0x5bU & 0x3fff) + 0xf0000) == '\0') {
      bVar5 = DAT_00e242;
      uVar6 = lib_sub_u16_sat_s16((ushort)*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) << 8,
                                  (ushort)bVar5 << 8);
      uVar4 = v_rpm_u8;
      uVar8 = v_air_charge;
      sVar7 = lib_map2d_u8_x8y16(0x7258,uVar4,uVar8);
      uVar8 = v_lam_osc_trim_lean;
      uVar8 = lib_lerp_s16(uVar8,uVar6,sVar7 << 8);
      v_lam_osc_trim_lean = uVar8;
      if (DAT_0f2281 != '\0') {
        sVar3 = v_lam_osc_trim_rich;
        sVar7 = v_lam_osc_trim_lean;
        uVar8 = lib_add_sat_s16(sVar3 / 2,sVar7 / 2);
        v_lam_osc_trim_lean = uVar8;
      }
      uVar8 = v_lam_osc_trim_lean;
      uVar8 = lib_clamp_s16(uVar8,DAT_0f1b26,DAT_0f1b24);
      v_lam_osc_trim_lean = uVar8;
    }
  }
  return;
}


/* ---- disassembly ----
0c3c82  mov [-r0],r9
0c3c84  mov [-r0],r8
0c3c86  mov [-r0],r7
0c3c88  mov [-r0],r6
0c3c8a  mov r8,r12
0c3c8c  movb RL4,[r8+#0x86]
0c3c90  movb [r8+#0x59],RL4
0c3c94  movb RL4,[r8+#0x58]
0c3c98  movbz r12,RL4
0c3c9a  mov r4,[r8+#0x3a]
0c3c9e  shr r4,#0x9
0c3ca0  movbz r13,RL4
0c3ca2  calls 0x099064
0c3ca6  mov r7,r8
0c3ca8  add r7,#0x53
0c3cac  movb [r7],RL4
0c3cae  mov r4,r8
0c3cb0  add r4,#0x55
0c3cb4  movb RL5,[r4]
0c3cb6  movbz r12,RL5
0c3cb8  movb RL4,[r7]
0c3cba  movbz r13,RL4
0c3cbc  movbz r14,0x1e88
0c3cc0  shl r14,#0x8
0c3cc2  calls 0x098580
0c3cc6  mov r5,r8
0c3cc8  add r5,#0x55
0c3ccc  movb [r5],RL4
0c3cce  jnb 0xfdb6.0xa,0x0c3d82
0c3cd2  movb RL4,[r8+#0x55]
0c3cd6  movbz r12,RL4
0c3cd8  movb RL4,[r7]
0c3cda  movbz r13,RL4
0c3cdc  calls 0x0990e2
0c3ce0  movb RL6,RL4
0c3ce2  cmpb RL6,0x1e89
0c3ce6  jmpr cc_ULE,0x0c3cf2
0c3ce8  movb RL4,0x1b22
0c3cec  movb [r8+#0x5b],RL4
0c3cf0  jmpr cc_UC,0x0c3d04
0c3cf2  LAB_0c3cf2: mov r1,r8
0c3cf4  add r1,#0x5b
0c3cf8  movb RL4,[r1]
0c3cfa  cmpb RL4,#0x0
0c3cfc  jmpr cc_ULE,0x0c3d04
0c3cfe  movb RL4,[r1]
0c3d00  subb RL4,#0x1
0c3d02  movb [r1],RL4
0c3d04  LAB_0c3d04: movb RL4,[r8+#0x5b]
0c3d08  cmpb RL4,#0x0
0c3d0a  jmpr cc_NE,0x0c3d82
0c3d0c  movb RL4,[r7]
0c3d0e  movbz r12,RL4
0c3d10  shl r12,#0x8
0c3d12  movbz r13,0xe242
0c3d16  shl r13,#0x8
0c3d18  calls 0x098ffa
0c3d1c  mov r9,r4
0c3d1e  mov r12,#0x7258
0c3d22  movbz r13,0xe2c0
0c3d26  mov r14,0xd046
0c3d2a  calls 0x097a54
0c3d2e  movbz r14,RL4
0c3d30  shl r14,#0x8
0c3d32  mov r12,0xc32a
0c3d36  mov r13,r9
0c3d38  calls 0x0985e2
0c3d3c  mov 0xc32a,r4
0c3d40  movb RL4,0x2281
0c3d44  cmpb RL4,#0x0
0c3d46  jmpr cc_EQ,0x0c3d6e
0c3d48  mov r12,0xc32c
0c3d4c  mov r4,#0x2
0c3d4e  mov 0xfe0e,r12
0c3d52  div r4
0c3d54  mov r12,0xfe0e
0c3d58  mov r13,0xc32a
0c3d5c  mov 0xfe0e,r13
0c3d60  div r4
0c3d62  mov r13,0xfe0e
0c3d66  calls 0x0984b2
0c3d6a  mov 0xc32a,r4
0c3d6e  LAB_0c3d6e: mov r12,0xc32a
0c3d72  mov r13,0x1b26
0c3d76  mov r14,0x1b24
0c3d7a  calls 0x0989e8
0c3d7e  mov 0xc32a,r4
0c3d82  LAB_0c3d82: mov r6,[r0+]
0c3d84  mov r7,[r0+]
0c3d86  mov r8,[r0+]
0c3d88  mov r9,[r0+]
0c3d8a  rets
*/
