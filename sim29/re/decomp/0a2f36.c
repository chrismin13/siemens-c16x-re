// kwp_dtc_list_pack @ 0a2f36  (936 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Helper (kwp_svc_18_read_dtcs 0a1428): scans DTC table 0xC3E0 (count 0xC3D0, 10 B/entry), filters
   confirmed/pending/active bits (0xC3EE.8..10, !bit6) and packs 2-byte P-codes + status into KWP
   $58 buffer */

undefined2 kwp_dtc_list_pack(ushort param_1,ushort param_2,ushort param_3)

{
  short sVar1;
  undefined2 uVar2;
  short sVar3;
  byte bVar4;
  undefined2 in_r4;
  undefined1 uVar6;
  ushort uVar5;
  ushort uVar7;
  ushort uVar8;
  bool bVar9;
  ushort uVar10;
  char local_16;
  byte local_12;
  byte local_e;
  byte local_d;
  byte local_a;
  
  uVar6 = (undefined1)((ushort)in_r4 >> 8);
  local_16 = '\0';
  local_a = 0;
  *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 0;
  uVar10 = param_3;
  for (; bVar4 = v_obd_dtc_slot_cnt, local_a < bVar4; local_a = local_a + 1) {
    sVar3 = (ushort)local_a * 10;
    uVar5 = sVar3 + 0xc3ea;
    uVar8 = sVar3 + 0xc3ee;
    if (((((*(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) & 0x400) != 0) ||
         ((*(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) & 0x200) != 0)) ||
        ((*(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) & 0x100) != 0)) &&
       (uVar5 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000), (uVar5 & 0x40) == 0)) {
      sVar1 = *(short *)((uint3)(sVar3 + 0xc3ecU & 0x3fff) + 0xf0000);
      local_12 = (byte)((ushort)*(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) >> 0xc) |
                 (byte)((*(ushort *)
                          ((uint3)(*(ushort *)((uint3)(ushort)(sVar1 * 10) + 0x9231c) & 0x3fff) +
                          0xf0000) >> 6 & 1) << 4);
      if ((*(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) & 0x100) == 0) {
        if (((*(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) & 0x200) != 0) ||
           ((*(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) & 0x400) != 0)) {
          local_12 = local_12 | 0x60;
        }
      }
      else {
        local_12 = local_12 | 0x20;
      }
      if ((*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)(sVar1 * 10 + 0x631aU & 0x3fff) +
                                                         0xf0000) + 0x10U & 0x3fff) + 0xf0000) & 0xf
                            ) + 0xf0cbe) & 0xc) != 0) {
        local_12 = local_12 | 0x80;
      }
      if ((*(ushort *)((uint3)(ushort)(sVar1 * 10) + 0x9231e) & 0xf) == 3) {
        if (sVar1 == 0x79) {
          uVar5 = v_obd_misf_cyl_conf;
        }
        else if (sVar1 == 0x7a) {
          uVar5 = DAT_00c64c;
        }
        else {
          uVar5 = DAT_00c64e;
        }
        if ((uVar5 & 0x1000) != 0) {
          _DAT_00f5e0 = DAT_0f0d24;
        }
        bVar9 = false;
        uVar8 = param_3;
        while ((uVar8 <= uVar10 - 3 && (!bVar9))) {
          uVar7 = uVar8 + 1;
          if (*(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) == DAT_00f5e1) {
            uVar8 = uVar8 + 2;
            if (*(char *)((uint3)(uVar7 & 0x3fff) + 0xf0000) == DAT_00f5e0) {
              bVar9 = true;
            }
          }
          else {
            uVar8 = uVar8 + 2;
          }
        }
        if ((!bVar9) && (*(byte *)((uint3)(param_2 & 0x3fff) + 0xf0000) + 2 < (param_1 & 0xff))) {
          *(char *)((uint3)(uVar10 & 0x3fff) + 0xf0000) = DAT_00f5e1;
          uVar8 = uVar10 + 2;
          *(char *)((uint3)(uVar10 + 1 & 0x3fff) + 0xf0000) = DAT_00f5e0;
          uVar10 = uVar10 + 3;
          *(byte *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = local_12;
          *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) =
               *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) + '\x03';
        }
        if ((uVar5 & 0x2000) != 0) {
          _DAT_00f5e0 = DAT_0f0d22;
        }
        bVar9 = false;
        uVar8 = param_3;
        while ((uVar8 <= uVar10 - 3 && (!bVar9))) {
          uVar7 = uVar8 + 1;
          if (*(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) == DAT_00f5e1) {
            uVar8 = uVar8 + 2;
            if (*(char *)((uint3)(uVar7 & 0x3fff) + 0xf0000) == DAT_00f5e0) {
              bVar9 = true;
            }
          }
          else {
            uVar8 = uVar8 + 2;
          }
        }
        if (bVar9) {
          local_16 = '\x01';
        }
        else if (*(byte *)((uint3)(param_2 & 0x3fff) + 0xf0000) + 2 < (param_1 & 0xff)) {
          *(char *)((uint3)(uVar10 & 0x3fff) + 0xf0000) = DAT_00f5e1;
          uVar8 = uVar10 + 2;
          *(char *)((uint3)(uVar10 + 1 & 0x3fff) + 0xf0000) = DAT_00f5e0;
          uVar10 = uVar10 + 3;
          *(byte *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = local_12;
          *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) =
               *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) + '\x03';
          local_16 = '\x01';
        }
        else {
          local_16 = '\x02';
        }
        local_d = 0;
        do {
          uVar8 = (ushort)local_d;
          if ((1 << uVar8 & uVar5) != 0) {
            uVar2 = *(undefined2 *)((uint3)local_d * 2 + 0xf0d1a);
            bVar9 = false;
            uVar8 = param_3;
            while( true ) {
              DAT_00f5e1 = (char)((ushort)uVar2 >> 8);
              if ((uVar10 - 3 < uVar8) || (bVar9)) break;
              uVar7 = uVar8 + 1;
              if (*(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) == DAT_00f5e1) {
                uVar8 = uVar8 + 2;
                DAT_00f5e0 = (char)uVar2;
                if (*(char *)((uint3)(uVar7 & 0x3fff) + 0xf0000) == DAT_00f5e0) {
                  bVar9 = true;
                }
              }
              else {
                uVar8 = uVar8 + 2;
              }
            }
            _DAT_00f5e0 = uVar2;
            if (bVar9) {
              uVar8 = CONCAT11((char)(uVar10 - 3 >> 8),1);
              local_16 = '\x01';
            }
            else {
              uVar8 = *(byte *)((uint3)(param_2 & 0x3fff) + 0xf0000) + 2;
              if ((param_1 & 0xff) <= uVar8) {
                uVar6 = (undefined1)(uVar8 >> 8);
                local_16 = '\x02';
                break;
              }
              uVar8 = uVar10 + 1;
              *(char *)((uint3)(uVar10 & 0x3fff) + 0xf0000) = DAT_00f5e1;
              _DAT_00f5e0 = uVar2;
              uVar7 = uVar10 + 2;
              *(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = DAT_00f5e0;
              uVar10 = uVar10 + 3;
              *(byte *)((uint3)(uVar7 & 0x3fff) + 0xf0000) = local_12;
              *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) =
                   *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) + '\x03';
              uVar8 = CONCAT11((char)(uVar8 >> 8),1);
              local_16 = '\x01';
            }
          }
          uVar6 = (undefined1)(uVar8 >> 8);
          local_d = local_d + 1;
        } while (local_d < 4);
      }
      else {
        uVar5 = *(ushort *)((uint3)(sVar3 + 0xc3eeU & 0x3fff) + 0xf0000);
        local_e = 0;
        do {
          if ((uVar5 >> 0xc & 1 << (ushort)local_e) == 0) {
            uVar6 = 0;
          }
          else {
            uVar2 = *(undefined2 *)
                     ((uint3)(*(short *)((uint3)(ushort)(sVar1 * 10) + 0x9231a) +
                              (ushort)local_e * 2 & 0x3fff) + 0xf0000);
            bVar9 = false;
            uVar8 = param_3;
            while( true ) {
              DAT_00f5e1 = (char)((ushort)uVar2 >> 8);
              if ((uVar10 - 3 < uVar8) || (bVar9)) break;
              uVar7 = uVar8 + 1;
              if (*(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) == DAT_00f5e1) {
                uVar8 = uVar8 + 2;
                DAT_00f5e0 = (char)uVar2;
                if (*(char *)((uint3)(uVar7 & 0x3fff) + 0xf0000) == DAT_00f5e0) {
                  bVar9 = true;
                }
              }
              else {
                uVar8 = uVar8 + 2;
              }
            }
            _DAT_00f5e0 = uVar2;
            if (bVar9) {
              uVar6 = (undefined1)(uVar10 - 3 >> 8);
            }
            else {
              uVar8 = *(byte *)((uint3)(param_2 & 0x3fff) + 0xf0000) + 2;
              if ((param_1 & 0xff) <= uVar8) {
                uVar6 = (undefined1)(uVar8 >> 8);
                local_16 = '\x02';
                break;
              }
              *(char *)((uint3)(uVar10 & 0x3fff) + 0xf0000) = DAT_00f5e1;
              _DAT_00f5e0 = uVar2;
              uVar8 = uVar10 + 2;
              *(char *)((uint3)(uVar10 + 1 & 0x3fff) + 0xf0000) = DAT_00f5e0;
              uVar6 = (undefined1)(uVar10 + 1 >> 8);
              uVar10 = uVar10 + 3;
              *(byte *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = local_12;
              *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) =
                   *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) + '\x03';
            }
          }
          local_16 = '\x01';
          local_e = local_e + 1;
        } while (local_e < 4);
      }
      uVar5 = CONCAT11(uVar6,local_16);
      if (local_16 == '\x02') break;
    }
    uVar6 = (undefined1)(uVar5 >> 8);
  }
  return CONCAT11(uVar6,local_16);
}


/* ---- disassembly ----
0a2f36  mov [-r0],r9
0a2f38  mov [-r0],r8
0a2f3a  mov [-r0],r7
0a2f3c  mov [-r0],r6
0a2f3e  sub r0,#0xe
0a2f42  movb RL4,#0x0
0a2f44  movb [r0],RL4
0a2f46  movb RL5,#0x0
0a2f48  movb [r0+#0xc],RL5
0a2f4c  movb RL3,#0x0
0a2f4e  movb [r13],RL3
0a2f50  mov [r0+#0xa],r14
0a2f54  jmpa cc_UC,0x0a32c2
0a2f58  LAB_0a2f58: mov r4,#0xc3ea
0a2f5c  movb RL5,[r0+#0xc]
0a2f60  movbz r5,RL5
0a2f62  mov r2,r5
0a2f64  shl r2,#0x2
0a2f66  add r2,r5
0a2f68  shl r2,#0x1
0a2f6a  add r4,r2
0a2f6c  mov [r0+#0x2],r4
0a2f70  mov r1,r4
0a2f72  add r1,#0x4
0a2f74  mov r5,[r1]
0a2f76  jb r5.0xa,0x0a2f8a
0a2f7a  mov r5,[r1]
0a2f7c  jb r5.0x9,0x0a2f8a
0a2f80  mov r5,[r1]
0a2f82  jb r5.0x8,0x0a2f8a
0a2f86  jmpa cc_UC,0x0a32b8
0a2f8a  LAB_0a2f8a: mov r4,[r1]
0a2f8c  jnb r4.0x6,0x0a2f94
0a2f90  jmpa cc_UC,0x0a32b8
0a2f94  LAB_0a2f94: movb RL4,#0x1
0a2f96  movb [r0],RL4
0a2f98  mov r4,[r0+#0x2]
0a2f9c  mov r7,[r4+#0x2]
0a2fa0  mov r2,r4
0a2fa2  add r2,#0x4
0a2fa4  mov r5,[r2]
0a2fa6  mov [r0+#0x6],r5
0a2faa  mov r3,[r1]
0a2fac  shr r3,#0xc
0a2fae  and r3,#0xf
0a2fb2  movb [r0+#0x4],RL3
0a2fb6  mov r3,r7
0a2fb8  shl r3,#0x2
0a2fba  add r3,r7
0a2fbc  shl r3,#0x1
0a2fbe  mov r10,[r3+#0x631c]
0a2fc2  mov r3,[r10]
0a2fc4  shr r3,#0x6
0a2fc6  and r3,#0x1
0a2fc8  shl r3,#0x4
0a2fca  movb RL4,[r0+#0x4]
0a2fce  orb RL4,RL3
0a2fd0  movb [r0+#0x4],RL4
0a2fd4  mov r4,[r1]
0a2fd6  jnb r4.0x8,0x0a2fe8
0a2fda  movb RL4,[r0+#0x4]
0a2fde  orb RL4,#0x20
0a2fe2  movb [r0+#0x4],RL4
0a2fe6  jmpr cc_UC,0x0a3000
0a2fe8  LAB_0a2fe8: mov r4,[r1]
0a2fea  jb r4.0x9,0x0a2ff4
0a2fee  mov r4,[r1]
0a2ff0  jnb r4.0xa,0x0a3000
0a2ff4  LAB_0a2ff4: movb RL4,[r0+#0x4]
0a2ff8  orb RL4,#0x60
0a2ffc  movb [r0+#0x4],RL4
0a3000  LAB_0a3000: mov r4,#0x631a
0a3004  mov r5,r7
0a3006  shl r5,#0x2
0a3008  add r5,r7
0a300a  shl r5,#0x1
0a300c  add r4,r5
0a300e  mov r5,[r4]
0a3010  movb RL4,[r5+#0x10]
0a3014  movbz r4,RL4
0a3016  and r4,#0xf
0a301a  movb RL5,[r4+#0xcbe]
0a301e  movb [r0+#0xd],RL5
0a3022  andb RL5,#0xc
0a3026  cmpb RL5,#0x0
0a3028  jmpr cc_EQ,0x0a3036
0a302a  movb RL4,[r0+#0x4]
0a302e  orb RL4,#0x80
0a3032  movb [r0+#0x4],RL4
0a3036  LAB_0a3036: mov r4,r7
0a3038  shl r4,#0x2
0a303a  add r4,r7
0a303c  shl r4,#0x1
0a303e  mov r15,[r4+#0x631e]
0a3042  and r15,#0xf
0a3046  cmp r15,#0x3
0a3048  jmpr cc_EQ,0x0a310a
0a304a  mov r4,[r2]
0a304c  mov [r0+#0x6],r4
0a3050  movb RL4,#0x0
0a3052  movb [r0+#0x8],RL4
0a3056  LAB_0a3056: mov r4,[r0+#0x6]
0a305a  shr r4,#0xc
0a305c  and r4,#0xf
0a3060  movb RL5,[r0+#0x8]
0a3064  movbz r5,RL5
0a3066  mov r2,#0x1
0a3068  shl r2,r5
0a306a  and r4,r2
0a306c  cmp r4,#0x0
0a306e  jmpr cc_EQ,0x0a30f8
0a3070  mov r4,r7
0a3072  shl r4,#0x2
0a3074  add r4,r7
0a3076  shl r4,#0x1
0a3078  mov r5,[r4+#0x631a]
0a307c  movb RL4,[r0+#0x8]
0a3080  movbz r4,RL4
0a3082  shl r4,#0x1
0a3084  add r5,r4
0a3086  mov 0xf5e0,[r5]
0a308a  mov r6,[r0+#0xa]
0a308e  bclr r9.0x0
0a3090  jmpr cc_UC,0x0a30a8
0a3092  LAB_0a3092: movb RL4,[r6+]
0a3094  cmpb RL4,0xf5e1
0a3098  jmpr cc_NE,0x0a30a6
0a309a  movb RL4,[r6+]
0a309c  cmpb RL4,0xf5e0
0a30a0  jmpr cc_NE,0x0a30a8
0a30a2  bset r9.0x0
0a30a4  jmpr cc_UC,0x0a30a8
0a30a6  LAB_0a30a6: add r6,#0x1
0a30a8  LAB_0a30a8: mov r4,r14
0a30aa  sub r4,#0x3
0a30ac  cmp r6,r4
0a30ae  jmpr cc_UGT,0x0a30b4
0a30b0  jnb r9.0x0,0x0a3092
0a30b4  LAB_0a30b4: jb r9.0x0,0x0a30f4
0a30b8  movb RL4,[r13]
0a30ba  movbz r4,RL4
0a30bc  add r4,#0x2
0a30be  mov r5,r12
0a30c0  movbz r5,RL5
0a30c2  cmp r4,r5
0a30c4  jmpr cc_SLT,0x0a30ce
0a30c6  movb RL4,#0x2
0a30c8  movb [r0],RL4
0a30ca  jmpa cc_UC,0x0a32b2
0a30ce  LAB_0a30ce: mov r4,r14
0a30d0  add r14,#0x1
0a30d2  movb [r4],0xf5e1
0a30d6  mov r4,r14
0a30d8  add r14,#0x1
0a30da  movb [r4],0xf5e0
0a30de  movb RL4,[r0+#0x4]
0a30e2  mov r5,r14
0a30e4  add r14,#0x1
0a30e6  movb [r5],RL4
0a30e8  movb RL4,[r13]
0a30ea  addb RL4,#0x3
0a30ec  movb [r13],RL4
0a30ee  movb RL4,#0x1
0a30f0  movb [r0],RL4
0a30f2  jmpr cc_UC,0x0a30f8
0a30f4  LAB_0a30f4: movb RL4,#0x1
0a30f6  movb [r0],RL4
0a30f8  LAB_0a30f8: movb RL4,[r0+#0x8]
0a30fc  addb RL4,#0x1
0a30fe  movb [r0+#0x8],RL4
0a3102  cmpb RL4,#0x4
0a3104  jmpr cc_C,0x0a3056
0a3106  jmpa cc_UC,0x0a32b2
0a310a  LAB_0a310a: cmp r7,#0x79
0a310e  jmpr cc_NE,0x0a3116
0a3110  mov r8,0xc64a
0a3114  jmpr cc_UC,0x0a3126
0a3116  LAB_0a3116: cmp r7,#0x7a
0a311a  jmpr cc_NE,0x0a3122
0a311c  mov r8,0xc64c
0a3120  jmpr cc_UC,0x0a3126
0a3122  LAB_0a3122: mov r8,0xc64e
0a3126  LAB_0a3126: mov r4,#0x1000
0a312a  and r4,r8
0a312c  cmp r4,#0x0
0a312e  jmpr cc_EQ,0x0a3138
0a3130  mov r4,0xd24
0a3134  mov 0xf5e0,r4
0a3138  LAB_0a3138: mov r6,[r0+#0xa]
0a313c  bclr r9.0x0
0a313e  jmpr cc_UC,0x0a3156
0a3140  LAB_0a3140: movb RL4,[r6+]
0a3142  cmpb RL4,0xf5e1
0a3146  jmpr cc_NE,0x0a3154
0a3148  movb RL4,[r6+]
0a314a  cmpb RL4,0xf5e0
0a314e  jmpr cc_NE,0x0a3156
0a3150  bset r9.0x0
0a3152  jmpr cc_UC,0x0a3156
0a3154  LAB_0a3154: add r6,#0x1
0a3156  LAB_0a3156: mov r4,r14
0a3158  sub r4,#0x3
0a315a  cmp r6,r4
0a315c  jmpr cc_UGT,0x0a3162
0a315e  jnb r9.0x0,0x0a3140
0a3162  LAB_0a3162: jb r9.0x0,0x0a3194
0a3166  movb RL4,[r13]
0a3168  movbz r4,RL4
0a316a  add r4,#0x2
0a316c  mov r5,r12
0a316e  movbz r5,RL5
0a3170  cmp r4,r5
0a3172  jmpr cc_SGE,0x0a3194
0a3174  mov r4,r14
0a3176  add r14,#0x1
0a3178  movb [r4],0xf5e1
0a317c  mov r4,r14
0a317e  add r14,#0x1
0a3180  movb [r4],0xf5e0
0a3184  movb RL4,[r0+#0x4]
0a3188  mov r5,r14
0a318a  add r14,#0x1
0a318c  movb [r5],RL4
0a318e  movb RL4,[r13]
0a3190  addb RL4,#0x3
0a3192  movb [r13],RL4
0a3194  LAB_0a3194: mov r4,#0x2000
0a3198  and r4,r8
0a319a  cmp r4,#0x0
0a319c  jmpr cc_EQ,0x0a31a6
0a319e  mov r4,0xd22
0a31a2  mov 0xf5e0,r4
0a31a6  LAB_0a31a6: mov r6,[r0+#0xa]
0a31aa  bclr r9.0x0
0a31ac  jmpr cc_UC,0x0a31c4
0a31ae  LAB_0a31ae: movb RL4,[r6+]
0a31b0  cmpb RL4,0xf5e1
0a31b4  jmpr cc_NE,0x0a31c2
0a31b6  movb RL4,[r6+]
0a31b8  cmpb RL4,0xf5e0
0a31bc  jmpr cc_NE,0x0a31c4
0a31be  bset r9.0x0
0a31c0  jmpr cc_UC,0x0a31c4
0a31c2  LAB_0a31c2: add r6,#0x1
0a31c4  LAB_0a31c4: mov r4,r14
0a31c6  sub r4,#0x3
0a31c8  cmp r6,r4
0a31ca  jmpr cc_UGT,0x0a31d0
0a31cc  jnb r9.0x0,0x0a31ae
0a31d0  LAB_0a31d0: jb r9.0x0,0x0a320e
0a31d4  movb RL4,[r13]
0a31d6  movbz r4,RL4
0a31d8  add r4,#0x2
0a31da  mov r5,r12
0a31dc  movbz r5,RL5
0a31de  cmp r4,r5
0a31e0  jmpr cc_SGE,0x0a3208
0a31e2  mov r4,r14
0a31e4  add r14,#0x1
0a31e6  movb [r4],0xf5e1
0a31ea  mov r4,r14
0a31ec  add r14,#0x1
0a31ee  movb [r4],0xf5e0
0a31f2  movb RL4,[r0+#0x4]
0a31f6  mov r5,r14
0a31f8  add r14,#0x1
0a31fa  movb [r5],RL4
0a31fc  movb RL4,[r13]
0a31fe  addb RL4,#0x3
0a3200  movb [r13],RL4
0a3202  movb RL4,#0x1
0a3204  movb [r0],RL4
0a3206  jmpr cc_UC,0x0a3212
0a3208  LAB_0a3208: movb RL4,#0x2
0a320a  movb [r0],RL4
0a320c  jmpr cc_UC,0x0a3212
0a320e  LAB_0a320e: movb RL4,#0x1
0a3210  movb [r0],RL4
0a3212  LAB_0a3212: movb RL4,#0x0
0a3214  movb [r0+#0x9],RL4
0a3218  LAB_0a3218: movb RL4,[r0+#0x9]
0a321c  movbz r4,RL4
0a321e  mov r5,#0x1
0a3220  shl r5,r4
0a3222  and r5,r8
0a3224  cmp r5,#0x0
0a3226  jmpr cc_EQ,0x0a32a4
0a3228  movb RL4,[r0+#0x9]
0a322c  movbz r4,RL4
0a322e  shl r4,#0x1
0a3230  mov r5,[r4+#0xd1a]
0a3234  mov 0xf5e0,r5
0a3238  mov r6,[r0+#0xa]
0a323c  bclr r9.0x0
0a323e  jmpr cc_UC,0x0a3256
0a3240  LAB_0a3240: movb RL4,[r6+]
0a3242  cmpb RL4,0xf5e1
0a3246  jmpr cc_NE,0x0a3254
0a3248  movb RL4,[r6+]
0a324a  cmpb RL4,0xf5e0
0a324e  jmpr cc_NE,0x0a3256
0a3250  bset r9.0x0
0a3252  jmpr cc_UC,0x0a3256
0a3254  LAB_0a3254: add r6,#0x1
0a3256  LAB_0a3256: mov r4,r14
0a3258  sub r4,#0x3
0a325a  cmp r6,r4
0a325c  jmpr cc_UGT,0x0a3262
0a325e  jnb r9.0x0,0x0a3240
0a3262  LAB_0a3262: jb r9.0x0,0x0a32a0
0a3266  movb RL4,[r13]
0a3268  movbz r4,RL4
0a326a  add r4,#0x2
0a326c  mov r5,r12
0a326e  movbz r5,RL5
0a3270  cmp r4,r5
0a3272  jmpr cc_SLT,0x0a327a
0a3274  movb RL4,#0x2
0a3276  movb [r0],RL4
0a3278  jmpr cc_UC,0x0a32b2
0a327a  LAB_0a327a: mov r4,r14
0a327c  add r14,#0x1
0a327e  movb [r4],0xf5e1
0a3282  mov r4,r14
0a3284  add r14,#0x1
0a3286  movb [r4],0xf5e0
0a328a  movb RL4,[r0+#0x4]
0a328e  mov r5,r14
0a3290  add r14,#0x1
0a3292  movb [r5],RL4
0a3294  movb RL4,[r13]
0a3296  addb RL4,#0x3
0a3298  movb [r13],RL4
0a329a  movb RL4,#0x1
0a329c  movb [r0],RL4
0a329e  jmpr cc_UC,0x0a32a4
0a32a0  LAB_0a32a0: movb RL4,#0x1
0a32a2  movb [r0],RL4
0a32a4  LAB_0a32a4: movb RL4,[r0+#0x9]
0a32a8  addb RL4,#0x1
0a32aa  movb [r0+#0x9],RL4
0a32ae  cmpb RL4,#0x4
0a32b0  jmpr cc_C,0x0a3218
0a32b2  LAB_0a32b2: movb RL4,[r0]
0a32b4  cmpb RL4,#0x2
0a32b6  jmpr cc_EQ,0x0a32ce
0a32b8  LAB_0a32b8: movb RL4,[r0+#0xc]
0a32bc  addb RL4,#0x1
0a32be  movb [r0+#0xc],RL4
0a32c2  LAB_0a32c2: movb RL4,[r0+#0xc]
0a32c6  cmpb RL4,0xc3d0
0a32ca  jmpa cc_C,0x0a2f58
0a32ce  LAB_0a32ce: movb RL4,[r0]
0a32d0  add r0,#0xe
0a32d4  mov r6,[r0+]
0a32d6  mov r7,[r0+]
0a32d8  mov r8,[r0+]
0a32da  mov r9,[r0+]
0a32dc  rets
*/
