// obd_fault_report_deb @ 0b6b68  (1072 bytes)

/* debounced fault report (id, sym 1..8/0) via table 0x90E90 -> 40-byte cal record 0x72346..0x73066,
   slot table 0xD1FA (32 B x 10) */

void obd_fault_report_deb(byte param_1,byte param_2)

{
  short *psVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  undefined1 extraout_RH1;
  ushort uVar6;
  undefined1 extraout_RH1_00;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  char cVar10;
  ushort uVar11;
  ushort uVar12;
  short sVar13;
  byte local_c;
  char local_b;
  
  v_flt_status_tmp = 0;
  psVar1 = (short *)((ushort)param_1 * 8 + 0x8e90);
  sVar13 = *psVar1;
  if (param_2 == 0) {
    bVar8 = obd_fault_symptom_flags(param_1);
  }
  else {
    bVar8 = *(byte *)((uint3)(sVar13 + 0xf + (ushort)param_2 & 0x3fff) + 0x70000);
    if ((bVar8 & 1) == 0) {
      param_2 = 0;
    }
  }
  bVar9 = obd_fault_find_slot(param_1);
  uVar6 = CONCAT11(extraout_RH1,bVar9);
  uVar4 = (ushort)param_1 * 2;
  bVar7 = (&v_flt_id_state)[(uint3)param_1 * 2];
  if ((bVar7 & 0x20) == 0) {
    if ((bVar8 & 1) != 0) {
      local_c = *(byte *)((uint3)(uVar4 + 0xe24f & 0x3fff) + 0x70000);
      if (local_c < *(byte *)((uint3)(sVar13 + 3U & 0x3fff) + 0x70000)) {
        local_c = lib_add_sat_u8(local_c,*(undefined1 *)((uint3)(sVar13 + 2U & 0x3fff) + 0x70000));
      }
      local_b = '\0';
      if (bVar9 < v_flt_count) {
        local_b = *(char *)((uint3)bVar9 * 0x20 + 0xd204);
      }
      if (((*(byte *)((uint3)(sVar13 + 3U & 0x3fff) + 0x70000) <= local_c) && (local_b == '\0')) &&
         ((bVar7 = bVar7 | 0x20, param_2 == 0 ||
          (uVar11 = obd_fault_symptom_flags(param_1), (uVar11 & 8) == 0)))) {
        uVar11 = (ushort)(param_1 >> 4) * 2 + 0xe1d0;
        *(ushort *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar11 & 0x3fff) + 0x70000) & ~(1 << (param_1 & 0xf));
      }
      *(byte *)((uint3)(uVar4 + 0xe24f & 0x3fff) + 0x70000) = local_c;
    }
    (&v_flt_id_state)[uVar4] = bVar7;
  }
  if (((((v_eng_flags & 0x40) != 0) && ((bVar8 & 0x10) == 0)) || ((DAT_00fd2a & 2) != 0)) ||
     ((v_flt_count <= bVar9 && (param_2 == 0)))) {
    *(byte *)((uint3)(param_1 + 0xc81d & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(param_1 + 0xc81d & 0x3fff) + 0x70000) & 0xdb;
    goto LAB_0b6f88;
  }
  if (v_flt_count <= bVar9) {
    cVar10 = obd_fault_alloc_slot(param_1,param_2);
    uVar6 = CONCAT11(extraout_RH1_00,cVar10);
    if (cVar10 == -1) {
      if (param_2 == 0) {
        return;
      }
      v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
      v_flt_status_tmp = v_flt_status_tmp | 2;
      return;
    }
  }
  sVar5 = (uVar6 & 0xff) * 0x20;
  uVar11 = sVar5 + 0xd1fe;
  v_flt_status_tmp = (ushort)*(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000);
  uVar2 = sVar5 + 0xd200;
  bVar9 = *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000);
  uVar12 = (ushort)bVar9;
  if (((param_2 != 0) &&
      (uVar3 = sVar5 + 0xd1fc, *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) != '\0')) &&
     (*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) != param_2)) {
    if (uVar12 < 2) {
      DAT_00fd46 = DAT_00fd46 | 0x1000;
      *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) = param_2;
      *(undefined1 *)((uint3)(sVar5 + 0xd1fdU & 0x3fff) + 0x70000) =
           *(undefined1 *)
            ((uint3)(*(short *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000) + 7 + (ushort)param_2 &
                    0x3fff) + 0x70000);
    }
    else {
      param_2 = 0;
    }
  }
  if (param_2 != 0) {
    if ((((uVar12 == 0) && (*(char *)((uint3)(sVar5 + 0xd204U & 0x3fff) + 0x70000) == '\0')) &&
        (*(undefined1 *)((uint3)(sVar5 + 0xd204U & 0x3fff) + 0x70000) =
              *(undefined1 *)((uint3)(sVar13 + 4U & 0x3fff) + 0x70000), (v_eng_flags3 & 0x100) != 0)
        ) && (((*(byte *)((uint3)(sVar13 + 5U & 0x3fff) + 0x70000) &
               (byte)(1 << (ushort)(byte)(param_2 - 1))) != 0 && ((v_flt_status_tmp & 0x10) == 0))))
    {
      DAT_00c894 = (undefined1)uVar6;
      DAT_00fd46 = DAT_00fd46 | 0x2000;
    }
    uVar12 = uVar12 + *(byte *)((uint3)(sVar13 + 2U & 0x3fff) + 0x70000);
    if (*(byte *)((uint3)(sVar13 + 3U & 0x3fff) + 0x70000) <= uVar12) {
      uVar12 = (ushort)*(byte *)((uint3)(sVar13 + 3U & 0x3fff) + 0x70000);
      if (uVar12 == 0) {
        uVar12 = 1;
      }
      if (*(char *)((uint3)(sVar5 + 0xd204U & 0x3fff) + 0x70000) == '\0') {
        if ((v_flt_status_tmp & 0x10) == 0) {
          v_flt_status_tmp = v_flt_status_tmp | 0x5a;
LAB_0b6e94:
          v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
          DAT_00fd46 = DAT_00fd46 | 0x1000;
          uVar3 = sVar5 + 0xd202;
          if (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) != -1) {
            *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
                 *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) + '\x01';
          }
        }
        else if ((v_flt_status_tmp & 2) == 0) {
          v_flt_status_tmp = v_flt_status_tmp | 0x42;
          goto LAB_0b6e94;
        }
        if ((v_obd_dc_flags & 0x20) != 0) {
          obd_fault_test_status_upd(param_1,param_2);
          bVar7 = (&v_flt_id_state)[uVar4];
        }
        if ((((v_obd_dc_flags & 2) != 0) && ((bVar8 & 0x22) == 0x22)) &&
           (((bVar7 & 0x20) != 0 &&
            (uVar4 = sVar5 + 0xd1ff, (*(byte *)((uint3)(uVar4 & 0x3fff) + 0x70000) & 1) == 0)))) {
          uVar3 = sVar5 + 0xd201;
          if (*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) <
              *(byte *)((uint3)(sVar13 + 7U & 0x3fff) + 0x70000)) {
            *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
                 *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) + '\x01';
          }
          *(byte *)((uint3)(uVar4 & 0x3fff) + 0x70000) =
               *(byte *)((uint3)(uVar4 & 0x3fff) + 0x70000) | 1;
        }
        cVar10 = obd_fault_mil_cond(uVar6 & 0xff,uVar6);
        if ((cVar10 == '\0') && ((bVar7 & 8) == 0)) {
          v_flt_status_tmp = v_flt_status_tmp & 0xff7f;
        }
        else {
          v_flt_status_tmp = v_flt_status_tmp | 0x80;
        }
        if ((bVar8 & 8) == 0) {
          *(undefined1 *)((uint3)(sVar5 + 0xd203U & 0x3fff) + 0x70000) = c_flt_aging_cycles;
        }
        else {
          *(undefined1 *)((uint3)(sVar5 + 0xd203U & 0x3fff) + 0x70000) = c_flt_aging_cycles_b;
        }
        *(byte *)((uint3)(param_1 + 0xc81d & 0x3fff) + 0x70000) =
             *(byte *)((uint3)(param_1 + 0xc81d & 0x3fff) + 0x70000) | 0x24;
      }
    }
    *(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
         (byte)v_flt_status_tmp & 0xda | (&v_flt_id_flags)[param_1] & 0x25;
    *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) = (char)uVar12;
    goto LAB_0b6f88;
  }
  if (uVar12 == 0) {
    *(byte *)((uint3)(param_1 + 0xc81d & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(param_1 + 0xc81d & 0x3fff) + 0x70000) & 0xdb;
    if (((v_obd_dc_flags & 2) != 0) && ((bVar7 & 0x20) != 0)) {
      *(undefined1 *)((uint3)(sVar5 + 0xd201U & 0x3fff) + 0x70000) = 0;
      *(byte *)((uint3)(sVar5 + 0xd1ffU & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(sVar5 + 0xd1ffU & 0x3fff) + 0x70000) & 0xfe;
    }
    goto LAB_0b6f88;
  }
  if (((((v_flt_status_tmp & 2) == 0) && (param_1 != 1)) && (param_1 != 2)) && (param_1 != 3)) {
    *(byte *)((uint3)(param_1 + 0xc81d & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(param_1 + 0xc81d & 0x3fff) + 0x70000) & 0xdb;
    if (((v_obd_dc_flags & 2) != 0) && ((bVar7 & 0x20) != 0)) {
      *(undefined1 *)((uint3)(sVar5 + 0xd201U & 0x3fff) + 0x70000) = 0;
      *(byte *)((uint3)(sVar5 + 0xd1ffU & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(sVar5 + 0xd1ffU & 0x3fff) + 0x70000) & 0xfe;
    }
    if ((v_flt_status_tmp & 0x10) == 0) {
      if (((*(byte *)((uint3)(sVar13 + 0x10U & 0x3fff) + 0x70000) & 0x80) == 0) ||
         (uVar12 <= *(byte *)((uint3)(sVar13 + 2U & 0x3fff) + 0x70000))) {
LAB_0b6dc6:
        obd_fault_delete_slot(uVar6 & 0xff);
        goto LAB_0b6f88;
      }
      *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
           bVar9 - *(char *)((uint3)(sVar13 + 2U & 0x3fff) + 0x70000);
      goto LAB_0b6dc0;
    }
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
  }
  else {
    *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) = (char)(uVar12 - 1);
    if (uVar12 - 1 != 0) goto LAB_0b6f88;
    *(byte *)((uint3)(param_1 + 0xc81d & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(param_1 + 0xc81d & 0x3fff) + 0x70000) & 0xdb;
    if ((v_obd_dc_flags & 2) != 0) {
      *(undefined1 *)((uint3)(sVar5 + 0xd201U & 0x3fff) + 0x70000) = 0;
      *(byte *)((uint3)(sVar5 + 0xd1ffU & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(sVar5 + 0xd1ffU & 0x3fff) + 0x70000) & 0xfe;
    }
    if ((v_flt_status_tmp & 0x10) == 0) goto LAB_0b6dc6;
    if ((bVar7 & 8) == 0) {
      v_flt_status_tmp = v_flt_status_tmp & 0xff7f;
    }
    v_flt_status_tmp = v_flt_status_tmp & 0xfffd;
LAB_0b6dc0:
    v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
    DAT_00fd46 = DAT_00fd46 | 0x1000;
  }
  *(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
       (byte)v_flt_status_tmp & 0xda | (&v_flt_id_flags)[param_1] & 0x25;
LAB_0b6f88:
  obd_fault_count_active();
  return;
}


/* ---- disassembly ----
0b6b68  mov [-r0],r9
0b6b6a  mov [-r0],r8
0b6b6c  mov [-r0],r7
0b6b6e  mov [-r0],r6
0b6b70  sub r0,#0x4
0b6b72  mov r6,r12
0b6b74  mov r7,r13
0b6b76  mov 0xfd9c,0xff1c
0b6b7a  mov r12,#0x8e90
0b6b7e  movbz r13,RL6
0b6b80  shl r13,#0x3
0b6b82  add r12,r13
0b6b84  mov [r0+#0x2],r12
0b6b88  mov r12,[r12]
0b6b8a  cmpb RL7,#0x0
0b6b8c  jmpr cc_EQ,0x0b6ba2
0b6b8e  mov r13,r12
0b6b90  add r13,#0xf
0b6b94  movbz r14,RL7
0b6b96  add r13,r14
0b6b98  movb RL3,[r13]
0b6b9a  jb r3.0x0,0x0b6bae
0b6b9e  movb RL7,#0x0
0b6ba0  jmpr cc_UC,0x0b6bae
0b6ba2  LAB_0b6ba2: mov r8,r12
0b6ba4  movbz r12,RL6
0b6ba6  calls 0x0b74aa
0b6baa  movb RL3,RL4
0b6bac  mov r12,r8
0b6bae  LAB_0b6bae: mov r8,r3
0b6bb0  mov r9,r12
0b6bb2  movbz r12,RL6
0b6bb4  calls 0x0b7412
0b6bb8  movb RL1,RL4
0b6bba  mov r12,r9
0b6bbc  mov r3,r8
0b6bbe  movbz r14,RL6
0b6bc0  shl r14,#0x1
0b6bc2  movb RL2,[r14+#0xe24e]
0b6bc6  jb r2.0x5,0x0b6c7c
0b6bca  jnb r3.0x0,0x0b6c78
0b6bce  mov r8,#0xe24f
0b6bd2  add r8,r14
0b6bd4  movb [r0],[r8]
0b6bd6  mov r13,r12
0b6bd8  add r13,#0x3
0b6bda  movb RL4,[r13]
0b6bdc  movb RL5,[r0]
0b6bde  cmpb RL4,RL5
0b6be0  jmpr cc_ULE,0x0b6c0e
0b6be2  mov r9,r2
0b6be4  mov [-r0],r3
0b6be6  mov [-r0],r1
0b6be8  mov [-r0],r14
0b6bea  mov [-r0],r12
0b6bec  mov [-r0],r13
0b6bee  movbz r12,RL5
0b6bf0  mov r15,[r0+#0x2]
0b6bf4  movb RL2,[r15+#0x2]
0b6bf8  movbz r13,RL2
0b6bfa  calls 0x0a42ce
0b6bfe  movb [r0+#0xa],RL4
0b6c02  mov r13,[r0+]
0b6c04  mov r12,[r0+]
0b6c06  mov r14,[r0+]
0b6c08  mov r1,[r0+]
0b6c0a  mov r3,[r0+]
0b6c0c  mov r2,r9
0b6c0e  LAB_0b6c0e: movb RL4,#0x0
0b6c10  movb [r0+#0x1],RL4
0b6c14  cmpb RL1,0xc81a
0b6c18  jmpr cc_NC,0x0b6c26
0b6c1a  movbz r9,RL1
0b6c1c  shl r9,#0x5
0b6c1e  movb RL5,[r9+#0xd204]
0b6c22  movb [r0+#0x1],RL5
0b6c26  LAB_0b6c26: movb RL4,[r13]
0b6c28  movb RL5,[r0]
0b6c2a  cmpb RL4,RL5
0b6c2c  jmpr cc_UGT,0x0b6c76
0b6c2e  movb RL4,[r0+#0x1]
0b6c32  jmpr cc_NE,0x0b6c76
0b6c34  bset r2.0x5
0b6c36  cmpb RL7,#0x0
0b6c38  jmpr cc_EQ,0x0b6c58
0b6c3a  mov r9,r2
0b6c3c  mov [-r0],r3
0b6c3e  mov [-r0],r1
0b6c40  mov [-r0],r14
0b6c42  mov [-r0],r12
0b6c44  movbz r12,RL6
0b6c46  calls 0x0b74aa
0b6c4a  mov r12,[r0+]
0b6c4c  mov r14,[r0+]
0b6c4e  mov r1,[r0+]
0b6c50  mov r3,[r0+]
0b6c52  mov r2,r9
0b6c54  jb r4.0x3,0x0b6c76
0b6c58  LAB_0b6c58: mov r9,#0xe1d0
0b6c5c  movbz r4,RL6
0b6c5e  shr r4,#0x4
0b6c60  shl r4,#0x1
0b6c62  add r9,r4
0b6c64  mov r13,[r9]
0b6c66  movb RL4,RL6
0b6c68  and r4,#0xf
0b6c6c  mov r15,#0x1
0b6c6e  shl r15,r4
0b6c70  cpl r15
0b6c72  and r13,r15
0b6c74  mov [r9],r13
0b6c76  LAB_0b6c76: movb [r8],[r0]
0b6c78  LAB_0b6c78: movb [r14+#0xe24e],RL2
0b6c7c  LAB_0b6c7c: jnb 0xfdbe.0x6,0x0b6c88
0b6c80  jb r3.0x4,0x0b6c88
0b6c84  jmpa cc_UC,0x0b6f78
0b6c88  LAB_0b6c88: jnb 0xfd2a.0x1,0x0b6c90
0b6c8c  jmpa cc_UC,0x0b6f78
0b6c90  LAB_0b6c90: cmpb RL1,0xc81a
0b6c94  jmpr cc_C,0x0b6c9c
0b6c96  cmpb RL7,#0x0
0b6c98  jmpa cc_EQ,0x0b6f78
0b6c9c  LAB_0b6c9c: cmpb RL1,0xc81a
0b6ca0  jmpr cc_C,0x0b6cd2
0b6ca2  mov r8,r2
0b6ca4  mov r9,r3
0b6ca6  mov [-r0],r12
0b6ca8  mov [-r0],r14
0b6caa  movbz r12,RL6
0b6cac  movbz r13,RL7
0b6cae  calls 0x0b7850
0b6cb2  movb RL1,RL4
0b6cb4  mov r14,[r0+]
0b6cb6  mov r12,[r0+]
0b6cb8  mov r3,r9
0b6cba  mov r2,r8
0b6cbc  movb RL4,0xff1e
0b6cc0  cmpb RL4,RL1
0b6cc2  jmpr cc_NE,0x0b6cd2
0b6cc4  cmpb RL7,#0x0
0b6cc6  jmpa cc_EQ,0x0b6f8c
0b6cca  bset 0xfd9c.0x1
0b6ccc  bset 0xfd44.0x7
0b6cce  jmpa cc_UC,0x0b6f8c
0b6cd2  LAB_0b6cd2: mov r9,#0xd1fa
0b6cd6  movbz r8,RL1
0b6cd8  shl r8,#0x5
0b6cda  add r9,r8
0b6cdc  mov r10,r9
0b6cde  add r10,#0x4
0b6ce0  movb RL4,[r10]
0b6ce2  movbz r8,RL4
0b6ce4  mov 0xfd9c,r8
0b6ce8  mov r13,r9
0b6cea  add r13,#0x6
0b6cec  movb RL4,[r13]
0b6cee  movbz r8,RL4
0b6cf0  cmpb RL7,#0x0
0b6cf2  jmpr cc_EQ,0x0b6d20
0b6cf4  mov r15,r9
0b6cf6  add r15,#0x2
0b6cf8  movb RL4,[r15]
0b6cfa  jmpr cc_EQ,0x0b6d20
0b6cfc  movb RL4,[r15]
0b6cfe  cmpb RL4,RL7
0b6d00  jmpr cc_EQ,0x0b6d20
0b6d02  cmp r8,#0x1
0b6d04  jmpr cc_UGT,0x0b6d1e
0b6d06  bset 0xfd46.0xc
0b6d08  movb [r15],RL7
0b6d0a  mov r15,[r0+#0x2]
0b6d0e  mov r4,[r15]
0b6d10  add r4,#0x7
0b6d12  movbz r5,RL7
0b6d14  add r4,r5
0b6d16  movb RL4,[r4]
0b6d18  movb [r9+#0x3],RL4
0b6d1c  jmpr cc_UC,0x0b6d20
0b6d1e  LAB_0b6d1e: movb RL7,#0x0
0b6d20  LAB_0b6d20: cmpb RL7,#0x0
0b6d22  jmpa cc_NE,0x0b6e24
0b6d26  cmp r8,#0x0
0b6d28  jmpa cc_EQ,0x0b6df2
0b6d2c  jb 0xfd9c.0x1,0x0b6d3c
0b6d30  cmpb RL6,#0x1
0b6d32  jmpr cc_EQ,0x0b6d3c
0b6d34  cmpb RL6,#0x2
0b6d36  jmpr cc_EQ,0x0b6d3c
0b6d38  cmpb RL6,#0x3
0b6d3a  jmpr cc_NE,0x0b6d78
0b6d3c  LAB_0b6d3c: sub r8,#0x1
0b6d3e  mov r7,r8
0b6d40  movb [r13],RL7
0b6d42  cmp r8,#0x0
0b6d44  jmpa cc_NE,0x0b6f88
0b6d48  mov r8,#0xc81d
0b6d4c  movbz r7,RL6
0b6d4e  add r8,r7
0b6d50  movb RL7,[r8]
0b6d52  andb RL7,#0xdb
0b6d56  movb [r8],RL7
0b6d58  jnb 0xfd60.0x1,0x0b6d6a
0b6d5c  movb RL7,#0x0
0b6d5e  movb [r9+#0x7],RL7
0b6d62  add r9,#0x5
0b6d64  movb RL3,[r9]
0b6d66  bclr r3.0x0
0b6d68  movb [r9],RL3
0b6d6a  LAB_0b6d6a: jnb 0xfd9c.0x4,0x0b6dc6
0b6d6e  jb r2.0x3,0x0b6d74
0b6d72  bclr 0xfd9c.0x7
0b6d74  LAB_0b6d74: bclr 0xfd9c.0x1
0b6d76  jmpr cc_UC,0x0b6dc0
0b6d78  LAB_0b6d78: mov r7,#0xc81d
0b6d7c  movbz r14,RL6
0b6d7e  add r7,r14
0b6d80  movb RL3,[r7]
0b6d82  andb RL3,#0xdb
0b6d86  movb [r7],RL3
0b6d88  jnb 0xfd60.0x1,0x0b6d9e
0b6d8c  jnb r2.0x5,0x0b6d9e
0b6d90  movb RL7,#0x0
0b6d92  movb [r9+#0x7],RL7
0b6d96  add r9,#0x5
0b6d98  movb RL2,[r9]
0b6d9a  bclr r2.0x0
0b6d9c  movb [r9],RL2
0b6d9e  LAB_0b6d9e: jb 0xfd9c.0x4,0x0b6dd2
0b6da2  movb RL7,[r12+#0x10]
0b6da6  jnb r7.0x7,0x0b6dc6
0b6daa  mov r14,r12
0b6dac  add r14,#0x2
0b6dae  movb RL7,[r14]
0b6db0  movbz r9,RL7
0b6db2  cmp r9,r8
0b6db4  jmpr cc_NC,0x0b6dc6
0b6db6  movb RL7,[r14]
0b6db8  movbz r9,RL7
0b6dba  sub r8,r9
0b6dbc  mov r7,r8
0b6dbe  movb [r13],RL7
0b6dc0  LAB_0b6dc0: bset 0xfd44.0x7
0b6dc2  bset 0xfd46.0xc
0b6dc4  jmpr cc_UC,0x0b6dd6
0b6dc6  LAB_0b6dc6: mov r8,r1
0b6dc8  movbz r12,RL1
0b6dca  calls 0x0b7964
0b6dce  jmpa cc_UC,0x0b6f88
0b6dd2  LAB_0b6dd2: movb [r13],0xff1c
0b6dd6  LAB_0b6dd6: movbz r8,RL6
0b6dd8  movb RL6,[r8+#0xc81d]
0b6ddc  and r6,#0x25
0b6de0  mov r8,0xfd9c
0b6de4  and r8,#0xda
0b6de8  or r8,r6
0b6dea  mov r6,r8
0b6dec  movb [r10],RL6
0b6dee  jmpa cc_UC,0x0b6f88
0b6df2  LAB_0b6df2: mov r8,#0xc81d
0b6df6  movbz r6,RL6
0b6df8  add r8,r6
0b6dfa  movb RL6,[r8]
0b6dfc  andb RL6,#0xdb
0b6e00  movb [r8],RL6
0b6e02  jb 0xfd60.0x1,0x0b6e0a
0b6e06  jmpa cc_UC,0x0b6f88
0b6e0a  LAB_0b6e0a: jb r2.0x5,0x0b6e12
0b6e0e  jmpa cc_UC,0x0b6f88
0b6e12  LAB_0b6e12: movb RL6,#0x0
0b6e14  movb [r9+#0x7],RL6
0b6e18  add r9,#0x5
0b6e1a  movb RL7,[r9]
0b6e1c  bclr r7.0x0
0b6e1e  movb [r9],RL7
0b6e20  jmpa cc_UC,0x0b6f88
0b6e24  LAB_0b6e24: cmp r8,#0x0
0b6e26  jmpr cc_NE,0x0b6e58
0b6e28  mov r15,r9
0b6e2a  add r15,#0xa
0b6e2e  movb RL4,[r15]
0b6e30  jmpr cc_NE,0x0b6e58
0b6e32  movb RL4,[r12+#0x4]
0b6e36  movb [r15],RL4
0b6e38  jnb 0xfd7e.0x8,0x0b6e58
0b6e3c  movb RL4,[r12+#0x5]
0b6e40  movb RL5,RL7
0b6e42  subb RL5,#0x1
0b6e44  movbz r15,RL5
0b6e46  mov r5,#0x1
0b6e48  shl r5,r15
0b6e4a  andb RL4,RL5
0b6e4c  jmpr cc_EQ,0x0b6e58
0b6e4e  jb 0xfd9c.0x4,0x0b6e58
0b6e52  movb 0xc894,RL1
0b6e56  bset 0xfd46.0xd
0b6e58  LAB_0b6e58: movb RL4,[r12+#0x2]
0b6e5c  movbz r15,RL4
0b6e5e  add r8,r15
0b6e60  mov r15,r12
0b6e62  add r15,#0x3
0b6e64  movb RL4,[r15]
0b6e66  movbz r4,RL4
0b6e68  cmp r4,r8
0b6e6a  jmpa cc_UGT,0x0b6f5a
0b6e6e  movb RL4,[r15]
0b6e70  movbz r8,RL4
0b6e72  jmpr cc_NE,0x0b6e76
0b6e74  mov r8,#0x1
0b6e76  LAB_0b6e76: movb RL4,[r9+#0xa]
0b6e7a  jmpa cc_NE,0x0b6f5a
0b6e7e  jb 0xfd9c.0x4,0x0b6e8c
0b6e82  bset 0xfd9c.0x1
0b6e84  bset 0xfd9c.0x4
0b6e86  bset 0xfd9c.0x6
0b6e88  bset 0xfd9c.0x3
0b6e8a  jmpr cc_UC,0x0b6e94
0b6e8c  LAB_0b6e8c: jb 0xfd9c.0x1,0x0b6eac
0b6e90  bset 0xfd9c.0x1
0b6e92  bset 0xfd9c.0x6
0b6e94  LAB_0b6e94: bset 0xfd44.0x7
0b6e96  bset 0xfd46.0xc
0b6e98  mov r15,r9
0b6e9a  add r15,#0x8
0b6e9e  movb RL4,[r15]
0b6ea0  cmpb RL4,#0xff
0b6ea4  jmpr cc_NC,0x0b6eac
0b6ea6  movb RL4,[r15]
0b6ea8  addb RL4,#0x1
0b6eaa  movb [r15],RL4
0b6eac  LAB_0b6eac: jnb 0xfd60.0x5,0x0b6ed4
0b6eb0  mov [-r0],r3
0b6eb2  mov [-r0],r1
0b6eb4  mov [-r0],r14
0b6eb6  mov [-r0],r10
0b6eb8  mov [-r0],r13
0b6eba  mov [-r0],r12
0b6ebc  movbz r12,RL6
0b6ebe  movbz r13,RL7
0b6ec0  calls 0x0c8c7a
0b6ec4  mov r12,[r0+]
0b6ec6  mov r13,[r0+]
0b6ec8  mov r10,[r0+]
0b6eca  mov r14,[r0+]
0b6ecc  mov r1,[r0+]
0b6ece  mov r3,[r0+]
0b6ed0  movb RL2,[r14+#0xe24e]
0b6ed4  LAB_0b6ed4: jnb 0xfd60.0x1,0x0b6f0c
0b6ed8  movb RL7,RL3
0b6eda  and r7,#0x22
0b6ede  cmp r7,#0x22
0b6ee2  jmpr cc_NE,0x0b6f0c
0b6ee4  jnb r2.0x5,0x0b6f0c
0b6ee8  mov r14,r9
0b6eea  add r14,#0x5
0b6eec  movb RL7,[r14]
0b6eee  jb r7.0x0,0x0b6f0c
0b6ef2  mov r15,r9
0b6ef4  add r15,#0x7
0b6ef6  movb RL7,[r15]
0b6ef8  movb RL4,[r12+#0x7]
0b6efc  cmpb RL7,RL4
0b6efe  jmpr cc_NC,0x0b6f06
0b6f00  movb RL7,[r15]
0b6f02  addb RL7,#0x1
0b6f04  movb [r15],RL7
0b6f06  LAB_0b6f06: movb RL7,[r14]
0b6f08  bset r7.0x0
0b6f0a  movb [r14],RL7
0b6f0c  LAB_0b6f0c: mov r7,r2
0b6f0e  mov [-r0],r3
0b6f10  mov [-r0],r1
0b6f12  mov [-r0],r10
0b6f14  mov [-r0],r13
0b6f16  movbz r12,RL1
0b6f18  calls 0x0b7720
0b6f1c  mov r13,[r0+]
0b6f1e  mov r10,[r0+]
0b6f20  add r0,#0x2
0b6f22  mov r3,[r0+]
0b6f24  mov r2,r7
0b6f26  cmpb RL4,#0x0
0b6f28  jmpr cc_NE,0x0b6f2e
0b6f2a  jnb r2.0x3,0x0b6f32
0b6f2e  LAB_0b6f2e: bset 0xfd9c.0x7
0b6f30  jmpr cc_UC,0x0b6f34
0b6f32  LAB_0b6f32: bclr 0xfd9c.0x7
0b6f34  LAB_0b6f34: jnb r3.0x3,0x0b6f42
0b6f38  movb RL7,0x2cd
0b6f3c  movb [r9+#0x9],RL7
0b6f40  jmpr cc_UC,0x0b6f4a
0b6f42  LAB_0b6f42: movb RL7,0x2cc
0b6f46  movb [r9+#0x9],RL7
0b6f4a  LAB_0b6f4a: mov r9,#0xc81d
0b6f4e  movbz r7,RL6
0b6f50  add r9,r7
0b6f52  movb RL7,[r9]
0b6f54  orb RL7,#0x24
0b6f58  movb [r9],RL7
0b6f5a  LAB_0b6f5a: movbz r9,RL6
0b6f5c  movb RL6,[r9+#0xc81d]
0b6f60  and r6,#0x25
0b6f64  mov r9,0xfd9c
0b6f68  and r9,#0xda
0b6f6c  or r9,r6
0b6f6e  mov r6,r9
0b6f70  movb [r10],RL6
0b6f72  mov r6,r8
0b6f74  movb [r13],RL6
0b6f76  jmpr cc_UC,0x0b6f88
0b6f78  LAB_0b6f78: mov r8,#0xc81d
0b6f7c  movbz r9,RL6
0b6f7e  add r8,r9
0b6f80  movb RL6,[r8]
0b6f82  andb RL6,#0xdb
0b6f86  movb [r8],RL6
0b6f88  LAB_0b6f88: calls 0x0b79d4
0b6f8c  LAB_0b6f8c: add r0,#0x4
0b6f8e  mov r6,[r0+]
0b6f90  mov r7,[r0+]
0b6f92  mov r8,[r0+]
0b6f94  mov r9,[r0+]
0b6f96  rets
*/
