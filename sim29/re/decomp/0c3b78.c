// lam_pi_period_adapt_rich @ 0c3b78  (266 bytes)

/* Adapt rich-half switching period trim 0xC32C vs target 0xE242 using 8x8 gain map 0x93258
   (0xFD3FE) */

void lam_pi_period_adapt_rich(short param_1)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined2 uVar6;
  short sVar7;
  undefined2 uVar8;
  
  *(undefined1 *)((uint3)(param_1 + 0x58U & 0x3fff) + 0xf0000) =
       *(undefined1 *)((uint3)(param_1 + 0x87U & 0x3fff) + 0xf0000);
  uVar4 = lib_sub_sat_u8(*(undefined1 *)((uint3)(param_1 + 0x59U & 0x3fff) + 0xf0000),
                         *(ushort *)((uint3)(param_1 + 0x36U & 0x3fff) + 0xf0000) >> 9);
  uVar1 = param_1 + 0x52;
  *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar4;
  uVar4 = lib_lerp_u16(*(undefined1 *)((uint3)(param_1 + 0x54U & 0x3fff) + 0xf0000),
                       *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000),(ushort)DAT_0f1e8a << 8);
  *(undefined1 *)((uint3)(param_1 + 0x54U & 0x3fff) + 0xf0000) = uVar4;
  uVar2 = v_lam_adapt_flags;
  if ((uVar2 & 0x400) != 0) {
    bVar5 = lib_absdiff_u8(*(undefined1 *)((uint3)(param_1 + 0x54U & 0x3fff) + 0xf0000),
                           *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000));
    if (DAT_0f1e8b < bVar5) {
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
      uVar8 = v_lam_osc_trim_rich;
      uVar8 = lib_lerp_s16(uVar8,uVar6,sVar7 << 8);
      v_lam_osc_trim_rich = uVar8;
      if (DAT_0f2281 != '\0') {
        sVar3 = v_lam_osc_trim_rich;
        sVar7 = v_lam_osc_trim_lean;
        uVar8 = lib_add_sat_s16(sVar3 / 2,sVar7 / 2);
        v_lam_osc_trim_rich = uVar8;
      }
      uVar8 = v_lam_osc_trim_rich;
      uVar8 = lib_clamp_s16(uVar8,DAT_0f1b26,DAT_0f1b24);
      v_lam_osc_trim_rich = uVar8;
    }
  }
  return;
}


/* ---- disassembly ----
0c3b78  mov [-r0],r9
0c3b7a  mov [-r0],r8
0c3b7c  mov [-r0],r7
0c3b7e  mov [-r0],r6
0c3b80  mov r8,r12
0c3b82  movb RL4,[r8+#0x87]
0c3b86  movb [r8+#0x58],RL4
0c3b8a  movb RL4,[r8+#0x59]
0c3b8e  movbz r12,RL4
0c3b90  mov r4,[r8+#0x36]
0c3b94  shr r4,#0x9
0c3b96  movbz r13,RL4
0c3b98  calls 0x099064
0c3b9c  mov r7,r8
0c3b9e  add r7,#0x52
0c3ba2  movb [r7],RL4
0c3ba4  mov r4,r8
0c3ba6  add r4,#0x54
0c3baa  movb RL5,[r4]
0c3bac  movbz r12,RL5
0c3bae  movb RL4,[r7]
0c3bb0  movbz r13,RL4
0c3bb2  movbz r14,0x1e8a
0c3bb6  shl r14,#0x8
0c3bb8  calls 0x098580
0c3bbc  mov r5,r8
0c3bbe  add r5,#0x54
0c3bc2  movb [r5],RL4
0c3bc4  jnb 0xfdb6.0xa,0x0c3c78
0c3bc8  movb RL4,[r8+#0x54]
0c3bcc  movbz r12,RL4
0c3bce  movb RL4,[r7]
0c3bd0  movbz r13,RL4
0c3bd2  calls 0x0990e2
0c3bd6  movb RL6,RL4
0c3bd8  cmpb RL6,0x1e8b
0c3bdc  jmpr cc_ULE,0x0c3be8
0c3bde  movb RL4,0x1b22
0c3be2  movb [r8+#0x5b],RL4
0c3be6  jmpr cc_UC,0x0c3bfa
0c3be8  LAB_0c3be8: mov r1,r8
0c3bea  add r1,#0x5b
0c3bee  movb RL4,[r1]
0c3bf0  cmpb RL4,#0x0
0c3bf2  jmpr cc_ULE,0x0c3bfa
0c3bf4  movb RL4,[r1]
0c3bf6  subb RL4,#0x1
0c3bf8  movb [r1],RL4
0c3bfa  LAB_0c3bfa: movb RL4,[r8+#0x5b]
0c3bfe  cmpb RL4,#0x0
0c3c00  jmpr cc_NE,0x0c3c78
0c3c02  movb RL4,[r7]
0c3c04  movbz r12,RL4
0c3c06  shl r12,#0x8
0c3c08  movbz r13,0xe242
0c3c0c  shl r13,#0x8
0c3c0e  calls 0x098ffa
0c3c12  mov r9,r4
0c3c14  mov r12,#0x7258
0c3c18  movbz r13,0xe2c0
0c3c1c  mov r14,0xd046
0c3c20  calls 0x097a54
0c3c24  movbz r14,RL4
0c3c26  shl r14,#0x8
0c3c28  mov r12,0xc32c
0c3c2c  mov r13,r9
0c3c2e  calls 0x0985e2
0c3c32  mov 0xc32c,r4
0c3c36  movb RL4,0x2281
0c3c3a  cmpb RL4,#0x0
0c3c3c  jmpr cc_EQ,0x0c3c64
0c3c3e  mov r12,0xc32c
0c3c42  mov r4,#0x2
0c3c44  mov 0xfe0e,r12
0c3c48  div r4
0c3c4a  mov r12,0xfe0e
0c3c4e  mov r13,0xc32a
0c3c52  mov 0xfe0e,r13
0c3c56  div r4
0c3c58  mov r13,0xfe0e
0c3c5c  calls 0x0984b2
0c3c60  mov 0xc32c,r4
0c3c64  LAB_0c3c64: mov r12,0xc32c
0c3c68  mov r13,0x1b26
0c3c6c  mov r14,0x1b24
0c3c70  calls 0x0989e8
0c3c74  mov 0xc32c,r4
0c3c78  LAB_0c3c78: mov r6,[r0+]
0c3c7a  mov r7,[r0+]
0c3c7c  mov r8,[r0+]
0c3c7e  mov r9,[r0+]
0c3c80  rets
*/
