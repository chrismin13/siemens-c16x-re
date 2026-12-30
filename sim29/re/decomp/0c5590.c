// lam_cat_o2_purge_20ms @ 0c5590  (414 bytes)

/* 20 ms (0c49ce): integrates airflow into catalyst O2 load 0xD034 during DFCO (0xFD30.13) and
   commands post-DFCO rich catalyst clearing ([+0x7E]/[+0x80], 0xFDB4.14, maps
   0x93378/0x93380/0x93388) */

void lam_cat_o2_purge_20ms(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  undefined1 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  short sVar7;
  undefined2 uVar8;
  
  sVar2 = v_lam_bank_ptr;
  uVar1 = v_eng_state_flags;
  if (((uVar1 & 0x2000) == 0) && (uVar1 = v_lam_purge_flags, (uVar1 & 0x1000) != 0)) {
    bVar3 = v_ect;
    if ((DAT_0f1f34 < bVar3) &&
       ((uVar1 = DAT_00d262, DAT_0f1fc0 < uVar1 &&
        (*(short *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) == 4)))) {
      uVar1 = v_lam_cl_flags;
      if (((uVar1 & 0x200) == 0) &&
         ((uVar1 = v_lam_cat_o2_dfco_int, DAT_0f1b88 < uVar1 ||
          (*(short *)((uint3)(sVar2 + 0x7eU & 0x3fff) + 0xf0000) != 0)))) {
        uVar1 = v_lam_purge_flags;
        v_lam_purge_flags = uVar1 | 0x4000;
      }
      else {
        uVar1 = v_lam_purge_flags;
        v_lam_purge_flags = uVar1 & 0xbfff;
        *(undefined2 *)((uint3)(sVar2 + 0x7eU & 0x3fff) + 0xf0000) = 0;
      }
    }
    else {
      uVar1 = v_lam_purge_flags;
      v_lam_purge_flags = uVar1 & 0xbfff;
      *(undefined2 *)((uint3)(sVar2 + 0x7eU & 0x3fff) + 0xf0000) = 0;
    }
  }
  else {
    bVar3 = v_ect;
    if (((DAT_0f1f34 < bVar3) && (uVar1 = DAT_00d262, DAT_0f1fc0 < uVar1)) &&
       (*(short *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) == 4)) {
      uVar1 = v_lam_cl_flags;
      if ((((uVar1 & 0x200) != 0) || (*(short *)((uint3)(sVar2 + 0x7eU & 0x3fff) + 0xf0000) == 0))
         || ((ushort)DAT_0f21be < *(ushort *)((uint3)(sVar2 + 0xb8U & 0x3fff) + 0xf0000))) {
        uVar1 = v_lam_purge_flags;
        v_lam_purge_flags = uVar1 & 0xbfff;
        *(undefined2 *)((uint3)(sVar2 + 0x7eU & 0x3fff) + 0xf0000) = 0;
      }
    }
    else {
      uVar1 = v_lam_purge_flags;
      v_lam_purge_flags = uVar1 & 0xbfff;
      *(undefined2 *)((uint3)(sVar2 + 0x7eU & 0x3fff) + 0xf0000) = 0;
    }
  }
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x2000) == 0) {
    uVar1 = v_lam_purge_flags;
    if ((uVar1 & 0x8000) != 0) {
      uVar1 = v_lam_purge_flags;
      v_lam_purge_flags = uVar1 & 0x7fff;
      uVar1 = v_lam_purge_flags;
      if ((uVar1 & 0x4000) != 0) {
        uVar8 = v_lam_cat_o2_dfco_int;
        uVar8 = lib_map1d_u16_x16(0x7378,uVar8);
        uVar1 = sVar2 + 0x7e;
        uVar5 = lib_add_sat_u16(*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000),uVar8);
        if (DAT_0f1b74 < uVar5) {
          *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = DAT_0f1b74;
        }
        else {
          *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar5;
        }
      }
    }
    uVar1 = v_lam_flags_a;
    if ((uVar1 & 8) == 0) {
      uVar8 = v_air_cyl_flow;
      uVar6 = lib_mul_u16_shr16(uVar8,0x198);
      uVar8 = DAT_00d036;
      uVar8 = lib_add_sat_u16(uVar8,uVar6);
      DAT_00d036 = uVar8;
    }
    uVar1 = v_lam_purge_flags;
    if ((uVar1 & 0x4000) == 0) {
      uVar1 = v_lam_purge_flags;
      v_lam_purge_flags = uVar1 & 0xdfff;
      *(undefined1 *)((uint3)(sVar2 + 0x80U & 0x3fff) + 0xf0000) = 0;
    }
    else {
      uVar1 = v_lam_purge_flags;
      v_lam_purge_flags = uVar1 | 0x2000;
      sVar7 = lib_map1d_u8_x8(0x7388,*(undefined1 *)((uint3)(sVar2 + 0x150U & 0x3fff) + 0xf0000));
      uVar8 = v_air_cyl_flow;
      uVar8 = lib_mul_u16_shr16(uVar8,0x198);
      sVar7 = lib_mul_u16_shr16(uVar8,sVar7 << 8);
      if (sVar7 == 0) {
        sVar7 = 1;
      }
      uVar8 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar2 + 0x7eU & 0x3fff) + 0xf0000),sVar7);
      *(undefined2 *)((uint3)(sVar2 + 0x7eU & 0x3fff) + 0xf0000) = uVar8;
      uVar8 = v_air_cyl_flow;
      uVar4 = lib_map1d_u8_x16(0x7380,uVar8);
      *(undefined1 *)((uint3)(sVar2 + 0x80U & 0x3fff) + 0xf0000) = uVar4;
    }
  }
  else {
    uVar1 = v_lam_purge_flags;
    if ((uVar1 & 0x8000) == 0) {
      uVar1 = v_lam_purge_flags;
      v_lam_purge_flags = uVar1 | 0x8000;
      uVar1 = v_lam_flags_a;
      if ((uVar1 & 8) == 0) {
        v_lam_cat_o2_dfco_int = 0;
      }
      uVar1 = v_lam_purge_flags;
      v_lam_purge_flags = uVar1 & 0xdfff;
      *(undefined1 *)((uint3)(sVar2 + 0x80U & 0x3fff) + 0xf0000) = 0;
    }
    uVar1 = v_lam_flags_a;
    if ((uVar1 & 8) == 0) {
      uVar8 = v_air_cyl_flow;
      uVar6 = lib_mul_u16_shr16(uVar8,0x198);
      uVar8 = v_lam_cat_o2_dfco_int;
      uVar8 = lib_add_sat_u16(uVar8,uVar6);
      v_lam_cat_o2_dfco_int = uVar8;
      DAT_00d036 = 0;
    }
  }
  uVar8 = v_lam_purge_flags;
  uVar1 = v_eng_state_flags;
  uVar5 = v_lam_purge_flags;
  v_lam_purge_flags = uVar5 & 0xefff | ((uVar1 & 0x2000) >> 0xd) << 0xc;
  return;
}


/* ---- disassembly ----
0c5590  mov [-r0],r9
0c5592  mov [-r0],r8
0c5594  mov [-r0],r6
0c5596  mov r9,0xd008
0c559a  jb 0xfd30.0xd,0x0c55ec
0c559e  jnb 0xfdb4.0xc,0x0c55ec
0c55a2  movb RL4,0xe30e
0c55a6  cmpb RL4,0x1f34
0c55aa  jmpr cc_ULE,0x0c55e2
0c55ac  mov r4,0xd262
0c55b0  cmp r4,0x1fc0
0c55b4  jmpr cc_ULE,0x0c55e2
0c55b6  mov r5,[r9+#0x12a]
0c55ba  cmp r5,#0x4
0c55bc  jmpr cc_NE,0x0c55e2
0c55be  jb 0xfdae.0x9,0x0c55d8
0c55c2  mov r5,0xd034
0c55c6  cmp r5,0x1b88
0c55ca  jmpr cc_UGT,0x0c55d4
0c55cc  mov r2,[r9+#0x7e]
0c55d0  cmp r2,#0x0
0c55d2  jmpr cc_ULE,0x0c55d8
0c55d4  LAB_0c55d4: bset 0xfdb4.0xe
0c55d6  jmpr cc_UC,0x0c5632
0c55d8  LAB_0c55d8: bclr 0xfdb4.0xe
0c55da  mov r4,#0x0
0c55dc  mov [r9+#0x7e],r4
0c55e0  jmpr cc_UC,0x0c5632
0c55e2  LAB_0c55e2: bclr 0xfdb4.0xe
0c55e4  mov r4,#0x0
0c55e6  mov [r9+#0x7e],r4
0c55ea  jmpr cc_UC,0x0c5632
0c55ec  LAB_0c55ec: movb RL4,0xe30e
0c55f0  cmpb RL4,0x1f34
0c55f4  jmpr cc_ULE,0x0c562a
0c55f6  mov r4,0xd262
0c55fa  cmp r4,0x1fc0
0c55fe  jmpr cc_ULE,0x0c562a
0c5600  mov r5,[r9+#0x12a]
0c5604  cmp r5,#0x4
0c5606  jmpr cc_NE,0x0c562a
0c5608  jb 0xfdae.0x9,0x0c5620
0c560c  mov r5,[r9+#0x7e]
0c5610  cmp r5,#0x0
0c5612  jmpr cc_EQ,0x0c5620
0c5614  mov r5,[r9+#0xb8]
0c5618  movbz r2,0x21be
0c561c  cmp r5,r2
0c561e  jmpr cc_ULE,0x0c5632
0c5620  LAB_0c5620: bclr 0xfdb4.0xe
0c5622  mov r4,#0x0
0c5624  mov [r9+#0x7e],r4
0c5628  jmpr cc_UC,0x0c5632
0c562a  LAB_0c562a: bclr 0xfdb4.0xe
0c562c  mov r4,#0x0
0c562e  mov [r9+#0x7e],r4
0c5632  LAB_0c5632: jnb 0xfd30.0xd,0x0c5670
0c5636  jb 0xfdb4.0xf,0x0c564c
0c563a  bset 0xfdb4.0xf
0c563c  jb 0xfd4a.0x3,0x0c5644
0c5640  mov 0xd034,0xff1c
0c5644  LAB_0c5644: bclr 0xfdb4.0xd
0c5646  movb RL4,#0x0
0c5648  movb [r9+#0x80],RL4
0c564c  LAB_0c564c: jb 0xfd4a.0x3,0x0c5722
0c5650  mov r12,0xd04a
0c5654  mov r13,#0x198
0c5658  calls 0x098c20
0c565c  mov r13,r4
0c565e  mov r12,0xd034
0c5662  calls 0x09854e
0c5666  mov 0xd034,r4
0c566a  mov 0xd036,0xff1c
0c566e  jmpr cc_UC,0x0c5722
0c5670  LAB_0c5670: jnb 0xfdb4.0xf,0x0c56a4
0c5674  bclr 0xfdb4.0xf
0c5676  jnb 0xfdb4.0xe,0x0c56a4
0c567a  mov r12,#0x7378
0c567e  mov r13,0xd034
0c5682  calls 0x097dbc
0c5686  mov r13,r4
0c5688  mov r6,r9
0c568a  add r6,#0x7e
0c568e  mov r12,[r6]
0c5690  calls 0x09854e
0c5694  mov r8,r4
0c5696  cmp r8,0x1b74
0c569a  jmpr cc_ULE,0x0c56a2
0c569c  mov [r6],0x1b74
0c56a0  jmpr cc_UC,0x0c56a4
0c56a2  LAB_0c56a2: mov [r6],r8
0c56a4  LAB_0c56a4: jb 0xfd4a.0x3,0x0c56c2
0c56a8  mov r12,0xd04a
0c56ac  mov r13,#0x198
0c56b0  calls 0x098c20
0c56b4  mov r13,r4
0c56b6  mov r12,0xd036
0c56ba  calls 0x09854e
0c56be  mov 0xd036,r4
0c56c2  LAB_0c56c2: jnb 0xfdb4.0xe,0x0c571a
0c56c6  bset 0xfdb4.0xd
0c56c8  mov r12,#0x7388
0c56cc  movb RL4,[r9+#0x150]
0c56d0  movbz r13,RL4
0c56d2  calls 0x0979ca
0c56d6  movbz r4,RL4
0c56d8  shl r4,#0x8
0c56da  mov [-r0],r4
0c56dc  mov r12,0xd04a
0c56e0  mov r13,#0x198
0c56e4  calls 0x098c20
0c56e8  mov r12,r4
0c56ea  mov r13,[r0+]
0c56ec  calls 0x098c20
0c56f0  mov r8,r4
0c56f2  cmp r8,#0x0
0c56f4  jmpr cc_UGT,0x0c56f8
0c56f6  mov r8,#0x1
0c56f8  LAB_0c56f8: mov r6,r9
0c56fa  add r6,#0x7e
0c56fe  mov r12,[r6]
0c5700  mov r13,r8
0c5702  calls 0x09909e
0c5706  mov [r6],r4
0c5708  mov r12,#0x7380
0c570c  mov r13,0xd04a
0c5710  calls 0x098116
0c5714  movb [r9+#0x80],RL4
0c5718  jmpr cc_UC,0x0c5722
0c571a  LAB_0c571a: bclr 0xfdb4.0xd
0c571c  movb RL4,#0x0
0c571e  movb [r9+#0x80],RL4
0c5722  LAB_0c5722: bmov 0xfdb4.0xc,0xfd30.0xd
0c5726  mov r6,[r0+]
0c5728  mov r8,[r0+]
0c572a  mov r9,[r0+]
0c572c  rets
*/
