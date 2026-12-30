// lam_o2_dn_sample_task @ 0c64c6  (706 bytes)

/* 10 ms (0c49ce, 706B): samples downstream O2 ADC ch9 (0xD4F2 & 0x3FF), maintains 6-sample slope
   ring 0xCEFA[0..5] and rich/lean voltage envelopes [0xCE28+0xC2/+0xC4] */

void lam_o2_dn_sample_task(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  byte bVar5;
  
  sVar1 = v_lam_bank_ptr;
  uVar4 = DAT_00fda4;
  if ((uVar4 & 0x20) == 0) {
    uVar4 = DAT_00d4f2;
    *(ushort *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000) = uVar4 & 0x3ff;
  }
  uVar4 = v_eng_state_flags;
  if (((uVar4 & 0x100) == 0) && (uVar4 = v_eng_state_flags, (uVar4 & 0x8000) != 0)) {
    uVar4 = v_lam_flags_a;
    if ((uVar4 & 0x200) == 0) {
      uVar4 = v_lam_flags_a;
      if ((uVar4 & 0x1000) == 0) {
        sVar2 = lib_sub_u16_sat_s16(*(undefined2 *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000),
                                    *(undefined2 *)((uint3)(sVar1 + 0xd0U & 0x3fff) + 0xf0000));
        sVar2 = sVar2 << 6;
        *(undefined2 *)((uint3)(sVar1 + 0xd0U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000);
      }
      else {
        bVar5 = 0;
        do {
          (&DAT_00cefa)[bVar5] = 0;
          bVar5 = bVar5 + 1;
        } while (bVar5 < 6);
        sVar2 = -0x8000;
        *(undefined2 *)((uint3)(sVar1 + 0xd0U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000);
        uVar4 = v_lam_flags_a;
        v_lam_flags_a = uVar4 & 0xefff;
        uVar4 = v_lam_o2_flags;
        v_lam_o2_flags = uVar4 | 8;
        *(undefined1 *)((uint3)(sVar1 + 0xe0U & 0x3fff) + 0xf0000) = 0;
        *(undefined2 *)((uint3)(sVar1 + 0xdeU & 0x3fff) + 0xf0000) = 0;
      }
      if (5 < *(byte *)((uint3)(sVar1 + 0xe0U & 0x3fff) + 0xf0000)) {
        uVar4 = v_lam_o2_flags;
        v_lam_o2_flags = uVar4 | 8;
        *(undefined1 *)((uint3)(sVar1 + 0xe0U & 0x3fff) + 0xf0000) = 0;
      }
      uVar4 = v_lam_o2_flags;
      if ((uVar4 & 8) != 0) {
        *(short *)((uint3)(sVar1 + 0xdeU & 0x3fff) + 0xf0000) =
             *(short *)((uint3)(sVar1 + 0xdeU & 0x3fff) + 0xf0000) -
             *(short *)(sVar1 + 0xd2 +
                       (ushort)*(byte *)((uint3)(sVar1 + 0xe0U & 0x3fff) + 0xf0000) * 2);
      }
      *(short *)((uint3)(sVar1 + 0xd2 +
                         (ushort)*(byte *)((uint3)(sVar1 + 0xe0U & 0x3fff) + 0xf0000) * 2 & 0x3fff)
                + 0xf0000) = sVar2;
      uVar3 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar1 + 0xdeU & 0x3fff) + 0xf0000),sVar2);
      *(undefined2 *)((uint3)(sVar1 + 0xdeU & 0x3fff) + 0xf0000) = uVar3;
      uVar4 = v_lam_o2_flags;
      if ((uVar4 & 8) != 0) {
        *(short *)((uint3)(sVar1 + 200U & 0x3fff) + 0xf0000) =
             *(short *)((uint3)(sVar1 + 0xdeU & 0x3fff) + 0xf0000) / 6;
      }
      *(char *)((uint3)(sVar1 + 0xe0U & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(sVar1 + 0xe0U & 0x3fff) + 0xf0000) + '\x01';
      *(undefined2 *)((uint3)(sVar1 + 0xccU & 0x3fff) + 0xf0000) = 0;
      bVar5 = 0;
      do {
        uVar4 = lib_abs_s16_rt(*(undefined2 *)
                                ((uint3)(sVar1 + 0xd2 + (ushort)bVar5 * 2 & 0x3fff) + 0xf0000));
        if (*(ushort *)((uint3)(sVar1 + 0xccU & 0x3fff) + 0xf0000) < uVar4) {
          *(ushort *)((uint3)(sVar1 + 0xccU & 0x3fff) + 0xf0000) = uVar4;
        }
        bVar5 = bVar5 + 1;
      } while (bVar5 < 6);
    }
    else {
      uVar4 = v_lam_flags_a;
      v_lam_flags_a = uVar4 | 0x1000;
    }
    uVar4 = v_eng_state_flags;
    if ((uVar4 & 0x2000) == 0) {
      if (*(short *)((uint3)(sVar1 + 0xceU & 0x3fff) + 0xf0000) == 0) {
        uVar4 = v_lam_o2_flags;
        v_lam_o2_flags = uVar4 | 4;
        uVar3 = DAT_0f219a;
        if (*(ushort *)(sVar1 + 0xbe) <= *(ushort *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000)) {
          uVar3 = DAT_0f219c;
        }
        uVar3 = lib_lerp_u16(*(undefined2 *)((uint3)(sVar1 + 0xc4U & 0x3fff) + 0xf0000),
                             *(short *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000) << 6,uVar3);
        *(undefined2 *)((uint3)(sVar1 + 0xc4U & 0x3fff) + 0xf0000) = uVar3;
        uVar4 = *(ushort *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000);
        if (uVar4 == *(ushort *)(sVar1 + 0xc0) || uVar4 < *(ushort *)(sVar1 + 0xc0)) {
          uVar3 = DAT_0f219c;
          if (*(short *)((uint3)(sVar1 + 200U & 0x3fff) + 0xf0000) < *(short *)(sVar1 + 0xca)) {
            *(undefined2 *)((uint3)((ushort)(sVar1 + 0xca) & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar1 + 200U & 0x3fff) + 0xf0000);
            uVar3 = DAT_0f219c;
          }
        }
        else {
          *(undefined2 *)((uint3)(sVar1 + 0xcaU & 0x3fff) + 0xf0000) = 0;
          uVar3 = DAT_0f219a;
        }
        uVar3 = lib_lerp_u16(*(undefined2 *)((uint3)(sVar1 + 0xc2U & 0x3fff) + 0xf0000),
                             *(short *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000) << 6,uVar3);
        *(undefined2 *)((uint3)(sVar1 + 0xc2U & 0x3fff) + 0xf0000) = uVar3;
        uVar3 = lib_absdiff_u16(*(undefined2 *)((uint3)(sVar1 + 0xc2U & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(sVar1 + 0xc4U & 0x3fff) + 0xf0000));
        uVar3 = lib_mul_u16_u8_shr8(uVar3,DAT_0f1a10);
        *(undefined2 *)((uint3)(sVar1 + 0xc6U & 0x3fff) + 0xf0000) = uVar3;
        uVar3 = lib_clamp_u16(*(undefined2 *)((uint3)(sVar1 + 0xc6U & 0x3fff) + 0xf0000),DAT_0f21ae,
                              0x3333);
        *(undefined2 *)((uint3)(sVar1 + 0xc6U & 0x3fff) + 0xf0000) = uVar3;
        uVar4 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar1 + 0xc2U & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(sVar1 + 0xc4U & 0x3fff) + 0xf0000));
        if ((ushort)(*(short *)((uint3)(sVar1 + 0xc6U & 0x3fff) + 0xf0000) * 2) < uVar4) {
          uVar4 = v_lam_o2_flags;
          v_lam_o2_flags = uVar4 & 0xfffd;
          uVar4 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar1 + 0xc2U & 0x3fff) + 0xf0000),
                                  *(undefined2 *)((uint3)(sVar1 + 0xc6U & 0x3fff) + 0xf0000));
          *(ushort *)((uint3)(sVar1 + 0xc0U & 0x3fff) + 0xf0000) = uVar4 >> 6;
          uVar4 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar1 + 0xc4U & 0x3fff) + 0xf0000),
                                  *(undefined2 *)((uint3)(sVar1 + 0xc6U & 0x3fff) + 0xf0000));
          *(ushort *)((uint3)(sVar1 + 0xbeU & 0x3fff) + 0xf0000) = uVar4 >> 6;
        }
        else {
          uVar4 = v_lam_o2_flags;
          v_lam_o2_flags = uVar4 | 2;
          uVar4 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar1 + 0xc2U & 0x3fff) + 0xf0000),
                                  *(undefined2 *)((uint3)(sVar1 + 0xc4U & 0x3fff) + 0xf0000));
          *(ushort *)((uint3)(sVar1 + 0xbeU & 0x3fff) + 0xf0000) = uVar4 >> 7;
          *(ushort *)((uint3)(sVar1 + 0xc0U & 0x3fff) + 0xf0000) = uVar4 >> 7;
          uVar3 = lib_add_sat_u16(*(short *)((uint3)(sVar1 + 0xc0U & 0x3fff) + 0xf0000) << 6,
                                  *(undefined2 *)((uint3)(sVar1 + 0xc6U & 0x3fff) + 0xf0000));
          *(undefined2 *)((uint3)(sVar1 + 0xc2U & 0x3fff) + 0xf0000) = uVar3;
          uVar3 = lib_sub_sat_u16(*(short *)((uint3)(sVar1 + 0xbeU & 0x3fff) + 0xf0000) << 6,
                                  *(undefined2 *)((uint3)(sVar1 + 0xc6U & 0x3fff) + 0xf0000));
          *(undefined2 *)((uint3)(sVar1 + 0xc4U & 0x3fff) + 0xf0000) = uVar3;
        }
      }
      else {
        *(short *)((uint3)(sVar1 + 0xceU & 0x3fff) + 0xf0000) =
             *(short *)((uint3)(sVar1 + 0xceU & 0x3fff) + 0xf0000) + -1;
      }
    }
    else {
      *(undefined2 *)((uint3)(sVar1 + 0xceU & 0x3fff) + 0xf0000) = DAT_0f1e40;
      uVar4 = v_lam_o2_flags;
      v_lam_o2_flags = uVar4 & 0xfffb;
      *(undefined2 *)((uint3)(sVar1 + 0xcaU & 0x3fff) + 0xf0000) = 0;
    }
  }
  else {
    *(undefined2 *)((uint3)(sVar1 + 0xcaU & 0x3fff) + 0xf0000) = 0;
  }
  return;
}


/* ---- disassembly ----
0c64c6  mov [-r0],r9
0c64c8  mov [-r0],r8
0c64ca  mov [-r0],r7
0c64cc  mov [-r0],r6
0c64ce  mov r7,0xd008
0c64d2  jb 0xfda4.0x5,0x0c64e2
0c64d6  mov r4,0xd4f2
0c64da  and r4,#0x3ff
0c64de  mov [r7+#0xb8],r4
0c64e2  LAB_0c64e2: jnb 0xfd30.0x8,0x0c64ea
0c64e6  jmpa cc_UC,0x0c6778
0c64ea  LAB_0c64ea: jb 0xfd30.0xf,0x0c64f2
0c64ee  jmpa cc_UC,0x0c6778
0c64f2  LAB_0c64f2: jnb 0xfd4a.0x9,0x0c64fa
0c64f6  jmpa cc_UC,0x0c6602
0c64fa  LAB_0c64fa: jnb 0xfd4a.0xc,0x0c652e
0c64fe  movb RL6,#0x0
0c6500  LAB_0c6500: mov r4,#0x0
0c6502  movbz r5,RL6
0c6504  shl r5,#0x1
0c6506  mov [r5+#0xcefa],r4
0c650a  addb RL6,#0x1
0c650c  cmpb RL6,#0x5
0c650e  jmpr cc_ULE,0x0c6500
0c6510  mov r9,#0x8000
0c6514  mov r4,[r7+#0xb8]
0c6518  mov [r7+#0xd0],r4
0c651c  bclr 0xfd4a.0xc
0c651e  bset 0xfdb0.0x3
0c6520  movb RL4,#0x0
0c6522  movb [r7+#0xe0],RL4
0c6526  mov r4,#0x0
0c6528  mov [r7+#0xde],r4
0c652c  jmpr cc_UC,0x0c654e
0c652e  LAB_0c652e: mov r4,r7
0c6530  add r4,#0xb8
0c6534  mov r12,[r4]
0c6536  mov r4,r7
0c6538  add r4,#0xd0
0c653c  mov r13,[r4]
0c653e  calls 0x098ffa
0c6542  mov r9,r4
0c6544  shl r9,#0x6
0c6546  mov r4,[r7+#0xb8]
0c654a  mov [r7+#0xd0],r4
0c654e  LAB_0c654e: mov r4,r7
0c6550  add r4,#0xe0
0c6554  movb RL5,[r4]
0c6556  cmpb RL5,#0x5
0c6558  jmpr cc_ULE,0x0c6562
0c655a  bset 0xfdb0.0x3
0c655c  movb RL4,#0x0
0c655e  movb [r7+#0xe0],RL4
0c6562  LAB_0c6562: jnb 0xfdb0.0x3,0x0c6582
0c6566  movb RL4,[r7+#0xe0]
0c656a  movbz r4,RL4
0c656c  shl r4,#0x1
0c656e  mov r2,r7
0c6570  add r2,#0xd2
0c6574  add r2,r4
0c6576  mov r4,r7
0c6578  add r4,#0xde
0c657c  mov r5,[r4]
0c657e  sub r5,[r2]
0c6580  mov [r4],r5
0c6582  LAB_0c6582: movb RL4,[r7+#0xe0]
0c6586  movbz r4,RL4
0c6588  shl r4,#0x1
0c658a  mov r5,r7
0c658c  add r5,#0xd2
0c6590  add r5,r4
0c6592  mov [r5],r9
0c6594  mov r4,r7
0c6596  add r4,#0xde
0c659a  mov r12,[r4]
0c659c  mov r13,r9
0c659e  calls 0x0984b2
0c65a2  mov r5,r7
0c65a4  add r5,#0xde
0c65a8  mov [r5],r4
0c65aa  jnb 0xfdb0.0x3,0x0c65c2
0c65ae  mov r4,[r7+#0xde]
0c65b2  mov r5,#0x6
0c65b4  mov 0xfe0e,r4
0c65b8  div r5
0c65ba  mov r4,0xfe0e
0c65be  mov [r7+#0xc8],r4
0c65c2  LAB_0c65c2: mov r4,r7
0c65c4  add r4,#0xe0
0c65c8  movb RL5,[r4]
0c65ca  addb RL5,#0x1
0c65cc  movb [r4],RL5
0c65ce  mov r4,#0x0
0c65d0  mov r5,r7
0c65d2  add r5,#0xcc
0c65d6  mov [r5],r4
0c65d8  movb RL6,#0x0
0c65da  LAB_0c65da: mov r4,r7
0c65dc  add r4,#0xd2
0c65e0  movbz r5,RL6
0c65e2  shl r5,#0x1
0c65e4  add r4,r5
0c65e6  mov r12,[r4]
0c65e8  calls 0x0df434
0c65ec  mov r8,r4
0c65ee  mov r4,[r7+#0xcc]
0c65f2  cmp r8,r4
0c65f4  jmpr cc_ULE,0x0c65fa
0c65f6  mov [r7+#0xcc],r8
0c65fa  LAB_0c65fa: addb RL6,#0x1
0c65fc  cmpb RL6,#0x5
0c65fe  jmpr cc_ULE,0x0c65da
0c6600  jmpr cc_UC,0x0c6604
0c6602  LAB_0c6602: bset 0xfd4a.0xc
0c6604  LAB_0c6604: jnb 0xfd30.0xd,0x0c660c
0c6608  jmpa cc_UC,0x0c6766
0c660c  LAB_0c660c: mov r4,r7
0c660e  add r4,#0xce
0c6612  mov r5,[r4]
0c6614  cmp r5,#0x0
0c6616  jmpa cc_NE,0x0c6758
0c661a  bset 0xfdb0.0x2
0c661c  mov r4,r7
0c661e  add r4,#0xb8
0c6622  mov r5,[r4]
0c6624  mov r2,r7
0c6626  add r2,#0xbe
0c662a  cmp r5,[r2]
0c662c  jmpr cc_NC,0x0c6634
0c662e  mov r8,0x219a
0c6632  jmpr cc_UC,0x0c6638
0c6634  LAB_0c6634: mov r8,0x219c
0c6638  LAB_0c6638: mov r4,r7
0c663a  add r4,#0xc4
0c663e  mov r12,[r4]
0c6640  mov r13,[r7+#0xb8]
0c6644  shl r13,#0x6
0c6646  mov r14,r8
0c6648  calls 0x098580
0c664c  mov r5,r7
0c664e  add r5,#0xc4
0c6652  mov [r5],r4
0c6654  mov r4,[r7+#0xb8]
0c6658  mov r2,r7
0c665a  add r2,#0xc0
0c665e  cmp r4,[r2]
0c6660  jmpr cc_ULE,0x0c666e
0c6662  mov r4,#0x0
0c6664  mov [r7+#0xca],r4
0c6668  mov r8,0x219a
0c666c  jmpr cc_UC,0x0c6686
0c666e  LAB_0c666e: mov r1,r7
0c6670  add r1,#0xc8
0c6674  mov r4,[r1]
0c6676  mov r2,r7
0c6678  add r2,#0xca
0c667c  cmp r4,[r2]
0c667e  jmpr cc_SGE,0x0c6682
0c6680  mov [r2],[r1]
0c6682  LAB_0c6682: mov r8,0x219c
0c6686  LAB_0c6686: mov r4,r7
0c6688  add r4,#0xc2
0c668c  mov r12,[r4]
0c668e  mov r13,[r7+#0xb8]
0c6692  shl r13,#0x6
0c6694  mov r14,r8
0c6696  calls 0x098580
0c669a  mov r5,r7
0c669c  add r5,#0xc2
0c66a0  mov [r5],r4
0c66a2  mov r12,[r7+#0xc2]
0c66a6  mov r13,[r7+#0xc4]
0c66aa  calls 0x099070
0c66ae  mov r12,r4
0c66b0  movbz r13,0x1a10
0c66b4  calls 0x098bee
0c66b8  mov r5,r7
0c66ba  add r5,#0xc6
0c66be  mov [r5],r4
0c66c0  mov r12,[r7+#0xc6]
0c66c4  mov r13,0x21ae
0c66c8  mov r14,#0x3333
0c66cc  calls 0x098a20
0c66d0  mov [r7+#0xc6],r4
0c66d4  mov r12,[r7+#0xc2]
0c66d8  mov r13,[r7+#0xc4]
0c66dc  calls 0x09909e
0c66e0  mov r8,r4
0c66e2  mov r4,[r7+#0xc6]
0c66e6  shl r4,#0x1
0c66e8  cmp r8,r4
0c66ea  jmpr cc_UGT,0x0c6730
0c66ec  bset 0xfdb0.0x1
0c66ee  mov r12,[r7+#0xc2]
0c66f2  mov r13,[r7+#0xc4]
0c66f6  calls 0x09854e
0c66fa  mov r8,r4
0c66fc  mov r4,r8
0c66fe  shr r4,#0x1
0c6700  shr r4,#0x6
0c6702  mov [r7+#0xbe],r4
0c6706  mov [r7+#0xc0],r4
0c670a  mov r12,[r7+#0xc0]
0c670e  shl r12,#0x6
0c6710  mov r13,[r7+#0xc6]
0c6714  calls 0x09854e
0c6718  mov [r7+#0xc2],r4
0c671c  mov r12,[r7+#0xbe]
0c6720  shl r12,#0x6
0c6722  mov r13,[r7+#0xc6]
0c6726  calls 0x09909e
0c672a  mov [r7+#0xc4],r4
0c672e  jmpr cc_UC,0x0c677e
0c6730  LAB_0c6730: bclr 0xfdb0.0x1
0c6732  mov r12,[r7+#0xc2]
0c6736  mov r13,[r7+#0xc6]
0c673a  calls 0x09909e
0c673e  shr r4,#0x6
0c6740  mov [r7+#0xc0],r4
0c6744  mov r12,[r7+#0xc4]
0c6748  mov r13,[r7+#0xc6]
0c674c  calls 0x09854e
0c6750  shr r4,#0x6
0c6752  mov [r7+#0xbe],r4
0c6756  jmpr cc_UC,0x0c677e
0c6758  LAB_0c6758: mov r4,r7
0c675a  add r4,#0xce
0c675e  mov r5,[r4]
0c6760  sub r5,#0x1
0c6762  mov [r4],r5
0c6764  jmpr cc_UC,0x0c677e
0c6766  LAB_0c6766: mov r4,0x1e40
0c676a  mov [r7+#0xce],r4
0c676e  bclr 0xfdb0.0x2
0c6770  mov r4,#0x0
0c6772  mov [r7+#0xca],r4
0c6776  jmpr cc_UC,0x0c677e
0c6778  LAB_0c6778: mov r4,#0x0
0c677a  mov [r7+#0xca],r4
0c677e  LAB_0c677e: mov r6,[r0+]
0c6780  mov r7,[r0+]
0c6782  mov r8,[r0+]
0c6784  mov r9,[r0+]
0c6786  rets
*/
