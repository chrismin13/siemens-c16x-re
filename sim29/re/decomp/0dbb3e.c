// lam_o2_rear_diag @ 0dbb3e  (840 bytes)

/* 100 ms (via 0c49ce, bank ptr 0xD008): downstream O2 sensor stuck/lean/rich/activity checks
   reporting DTCs 0x42, 0x43, 0x44 via 0ae28c */

ushort lam_o2_rear_diag(void)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  char cVar5;
  ushort in_r4;
  ushort uVar6;
  ushort uVar8;
  ushort uVar9;
  undefined1 uVar7;
  
  sVar3 = v_lam_bank_ptr;
  uVar8 = 0;
  uVar6 = DAT_00fdaa;
  if (((((uVar6 & 0x1000) == 0) || (uVar6 = v_o2_vss_flags, (uVar6 & 0x800) != 0)) ||
      (uVar6 = v_lam_sw_flags, (uVar6 & 0x40) == 0)) || (in_r4 = v_air_charge, in_r4 <= DAT_0f1ba6))
  {
    uVar6 = in_r4 & 0xff00;
    *(undefined1 *)((uint3)(sVar3 + 0x13eU & 0x3fff) + 0xf0000) = 0;
    *(undefined1 *)((uint3)(sVar3 + 0x13fU & 0x3fff) + 0xf0000) = 0;
  }
  else {
    uVar6 = sVar3 + 0x13e;
    if (*(byte *)((uint3)(uVar6 & 0x3fff) + 0xf0000) < DAT_0f1e4a) {
      *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) + '\x01';
      bVar1 = *(byte *)((uint3)(uVar6 & 0x3fff) + 0xf0000);
      uVar6 = CONCAT11((char)(in_r4 >> 8),bVar1);
      if (DAT_0f1e4a <= bVar1) {
        uVar6 = *(ushort *)((uint3)(sVar3 + 0x10aU & 0x3fff) + 0xf0000);
        *(ushort *)((uint3)(sVar3 + 0x144U & 0x3fff) + 0xf0000) = uVar6;
      }
    }
    else {
      uVar6 = *(ushort *)((uint3)(sVar3 + 0x144U & 0x3fff) + 0xf0000);
      if (uVar6 != *(ushort *)(sVar3 + 0x10a)) {
        *(undefined2 *)((uint3)(sVar3 + 0x144U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)((ushort)(sVar3 + 0x10a) & 0x3fff) + 0xf0000);
        uVar6 = *(ushort *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000);
        if ((uVar6 < DAT_0f21a8) &&
           (uVar6 = *(ushort *)((uint3)(sVar3 + 0x10cU & 0x3fff) + 0xf0000), uVar6 < DAT_0f1da0)) {
          uVar8 = sVar3 + 0x13f;
          bVar1 = *(byte *)((uint3)(uVar8 & 0x3fff) + 0xf0000);
          uVar7 = (undefined1)(uVar6 >> 8);
          uVar6 = CONCAT11(uVar7,bVar1);
          if (bVar1 < DAT_0f1ea6) {
            cVar5 = *(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) + '\x01';
            uVar6 = CONCAT11(uVar7,cVar5);
            *(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = cVar5;
            uVar8 = 0x10;
          }
          else {
            uVar8 = 0x12;
          }
        }
        else {
          uVar6 = uVar6 & 0xff00;
          *(undefined1 *)((uint3)(sVar3 + 0x13fU & 0x3fff) + 0xf0000) = 0;
          uVar8 = 0x10;
        }
      }
    }
  }
  uVar9 = v_lam_flags_a;
  if ((uVar9 & 8) == 0) {
    *(ushort *)((uint3)((ushort)PTR_DAT_0925ba & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0925ba & 0x3fff) + 0xf0000) & 0xffef |
         (uVar8 >> 4) << 4;
    if ((uVar8 >> 4 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_0925ba & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((uVar8 & 0xf) != 0)))) {
      obd_fault_report_deb(0x43,uVar8,DAT_0f1751,DAT_0f17a7,1);
    }
    uVar6 = 0;
    uVar8 = PSW;
    uVar9 = PSW;
    PSW = uVar9 & 0xffbf | ((uVar8 & 8) >> 3 ^ 1) << 6;
    uVar9 = PSW;
    uVar8 = v_vid_o2_flags;
    v_vid_o2_flags = uVar8 & 0x7fff | ((uVar9 & 0x40) >> 6) << 0xf;
  }
  uVar9 = 0;
  uVar8 = DAT_00fdaa;
  if (((uVar8 & 0x1000) != 0) && (uVar8 = v_o2_vss_flags, (uVar8 & 0x1000) == 0)) {
    uVar6 = *(ushort *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000);
    if (DAT_0f21a6 < uVar6) {
      uVar9 = 0x11;
    }
    else {
      uVar9 = 0x10;
    }
  }
  uVar8 = v_lam_flags_a;
  if ((uVar8 & 8) == 0) {
    *(ushort *)((uint3)((ushort)PTR_DAT_0925b0 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0925b0 & 0x3fff) + 0xf0000) & 0xffef |
         (uVar9 >> 4) << 4;
    if ((uVar9 >> 4 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_0925b0 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((uVar9 & 0xf) != 0)))) {
      obd_fault_report_deb(0x42,uVar9,DAT_0f1750,DAT_0f17a6,1);
    }
    uVar6 = 0;
    uVar8 = PSW;
    uVar9 = PSW;
    PSW = uVar9 & 0xffbf | ((uVar8 & 8) >> 3 ^ 1) << 6;
    uVar9 = PSW;
    uVar8 = v_o2_vss_flags;
    v_o2_vss_flags = uVar8 & 0xfffe | (uVar9 & 0x40) >> 6;
  }
  uVar9 = 0;
  uVar8 = v_lam_flags_a;
  if ((uVar8 & 8) == 0) {
    uVar8 = v_o2_vss_flags;
    v_o2_vss_flags = uVar8 & 0xfff7;
  }
  uVar8 = DAT_00fdaa;
  if (((uVar8 & 0x1000) != 0) && (uVar8 = v_o2_vss_flags, (uVar8 & 0x400) == 0)) {
    if ((*(ushort *)((uint3)(sVar3 + 0xb6U & 0x3fff) + 0xf0000) & 1) == 0) {
      uVar6 = 0;
    }
    else {
      uVar6 = *(ushort *)((uint3)(sVar3 + 0x12aU & 0x3fff) + 0xf0000);
      if ((uVar6 == 4) &&
         ((uVar6 = DAT_00d262, DAT_0f1fc2 < uVar6 ||
          ((uVar8 = v_lam_flags_a, (uVar8 & 8) == 0 &&
           (uVar8 = v_ign_coil_fault_flags, (uVar8 & 0x200) == 0)))))) {
        uVar6 = sVar3 + 0x14c;
        if (*(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) != -1) {
          *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) =
               *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) + '\x01';
        }
        if (*(short *)((uint3)(sVar3 + 0x10aU & 0x3fff) + 0xf0000) == *(short *)(sVar3 + 0x142)) {
          uVar8 = v_lam_flags_a;
          if ((uVar8 & 8) == 0) {
            uVar8 = v_o2_vss_flags;
            v_o2_vss_flags = uVar8 & 0xffef;
          }
        }
        else {
          *(undefined2 *)((uint3)((ushort)(sVar3 + 0x142) & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(sVar3 + 0x10aU & 0x3fff) + 0xf0000);
          uVar8 = v_lam_flags_a;
          if ((uVar8 & 8) == 0) {
            uVar8 = v_o2_vss_flags;
            v_o2_vss_flags = uVar8 | 0x10;
          }
        }
        uVar8 = *(ushort *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000);
        if ((DAT_0f2192 < uVar8) &&
           (uVar8 = *(ushort *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000), uVar8 < DAT_0f2196)) {
          uVar2 = sVar3 + 0x13d;
          uVar7 = (undefined1)(uVar8 >> 8);
          if (*(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000) != -1) {
            *(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
                 *(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000) + '\x01';
          }
          if ((DAT_0f1e4b <= *(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000)) &&
             (uVar8 = v_lam_flags_a, (uVar8 & 8) == 0)) {
            uVar8 = v_o2_vss_flags;
            v_o2_vss_flags = uVar8 | 8;
          }
        }
        else {
          uVar7 = (undefined1)(uVar8 >> 8);
          *(undefined1 *)((uint3)(sVar3 + 0x13dU & 0x3fff) + 0xf0000) = 0;
        }
        bVar1 = *(byte *)((uint3)(uVar6 & 0x3fff) + 0xf0000);
        uVar6 = CONCAT11(uVar7,bVar1);
        if ((((DAT_0f1e4b <= bVar1) ||
             ((uVar8 = v_lam_flags_a, (uVar8 & 8) == 0 && (uVar8 = v_o2_vss_flags, (uVar8 & 8) != 0)
              ))) && (uVar8 = v_lam_flags_a, (uVar8 & 8) == 0)) &&
           (uVar8 = v_o2_vss_flags, (uVar8 & 0x10) != 0)) {
          uVar6 = *(ushort *)((uint3)(sVar3 + 0x10cU & 0x3fff) + 0xf0000);
          if (((DAT_0f1da2 < uVar6) && (uVar8 = v_lam_flags_a, (uVar8 & 8) == 0)) &&
             (uVar8 = v_o2_vss_flags, (uVar8 & 8) != 0)) {
            uVar9 = 0x14;
          }
          else {
            uVar9 = 0x10;
          }
        }
        goto LAB_0dbdf0;
      }
    }
  }
  uVar6 = uVar6 & 0xff00;
  *(undefined1 *)((uint3)(sVar3 + 0x13dU & 0x3fff) + 0xf0000) = 0;
  *(undefined1 *)((uint3)(sVar3 + 0x14cU & 0x3fff) + 0xf0000) = 0;
  uVar8 = v_lam_flags_a;
  if ((uVar8 & 8) == 0) {
    uVar8 = v_o2_vss_flags;
    v_o2_vss_flags = uVar8 & 0xffef;
  }
LAB_0dbdf0:
  uVar8 = v_lam_flags_a;
  if ((uVar8 & 8) == 0) {
    *(ushort *)((uint3)((ushort)PTR_DAT_0925c4 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0925c4 & 0x3fff) + 0xf0000) & 0xffef |
         (uVar9 >> 4) << 4;
    if (uVar9 >> 4 == 0) {
      uVar6 = *(ushort *)((uint3)((ushort)PTR_DAT_0925c4 & 0x3fff) + 0xf0000) >> 8 & 1;
    }
    else {
      if (((*(ushort *)((uint3)((ushort)PTR_DAT_0925c4 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
         ((uVar9 & 0xf) != 0)) {
        obd_fault_report_deb(0x44,uVar9,DAT_0f1752,DAT_0f17a8,1);
        uVar6 = PSW;
        cVar5 = (char)((uVar6 & 0x40) >> 6);
      }
      else {
        cVar5 = '\0';
      }
      uVar6 = (ushort)cVar5;
    }
    uVar4 = PSW;
    uVar8 = PSW;
    uVar9 = PSW;
    PSW = uVar9 & 0xffbf | ((uVar8 & 8) >> 3 ^ 1) << 6;
    uVar4 = v_o2_vss_flags;
    uVar9 = PSW;
    uVar8 = v_o2_vss_flags;
    v_o2_vss_flags = uVar8 & 0xfffd | ((uVar9 & 0x40) >> 6) << 1;
  }
  uVar8 = DAT_00fdaa;
  if (((uVar8 & 0x1000) != 0) && (uVar8 = v_lam_flags_a, (uVar8 & 8) == 0)) {
    uVar4 = v_o2_vss_flags;
    uVar4 = v_vid_o2_flags;
    uVar4 = PSW;
    uVar4 = v_o2_vss_flags;
    uVar4 = v_vid_o2_flags;
    uVar9 = PSW;
    uVar8 = v_vid_o2_flags;
    v_vid_o2_flags = uVar8 & 0xbfff | ((uVar9 & 4) >> 2) << 0xe;
  }
  return uVar6;
}


/* ---- disassembly ----
0dbb3e  mov [-r0],r9
0dbb40  mov [-r0],r8
0dbb42  mov [-r0],r7
0dbb44  mov [-r0],r6
0dbb46  mov r9,0xd008
0dbb4a  mov r8,#0x0
0dbb4c  jnb 0xfdaa.0xc,0x0dbbdc
0dbb50  jb 0xfd8a.0xb,0x0dbbdc
0dbb54  jnb 0xfdb2.0x6,0x0dbbdc
0dbb58  mov r4,0xd046
0dbb5c  cmp r4,0x1ba6
0dbb60  jmpr cc_ULE,0x0dbbdc
0dbb62  mov r6,r9
0dbb64  add r6,#0x13e
0dbb68  movb RL4,[r6]
0dbb6a  cmpb RL4,0x1e4a
0dbb6e  jmpr cc_C,0x0dbbc4
0dbb70  mov r7,r9
0dbb72  add r7,#0x144
0dbb76  mov r4,[r7]
0dbb78  mov r1,r9
0dbb7a  add r1,#0x10a
0dbb7e  cmp r4,[r1]
0dbb80  jmpr cc_EQ,0x0dbbe6
0dbb82  mov [r7],[r1]
0dbb84  mov r4,[r9+#0xb8]
0dbb88  cmp r4,0x21a8
0dbb8c  jmpr cc_NC,0x0dbbb8
0dbb8e  mov r4,[r9+#0x10c]
0dbb92  cmp r4,0x1da0
0dbb96  jmpr cc_NC,0x0dbbb8
0dbb98  mov r7,r9
0dbb9a  add r7,#0x13f
0dbb9e  movb RL4,[r7]
0dbba0  cmpb RL4,0x1ea6
0dbba4  jmpr cc_C,0x0dbbac
0dbba6  mov r8,#0x12
0dbbaa  jmpr cc_UC,0x0dbbe6
0dbbac  LAB_0dbbac: movb RL4,[r7]
0dbbae  addb RL4,#0x1
0dbbb0  movb [r7],RL4
0dbbb2  mov r8,#0x10
0dbbb6  jmpr cc_UC,0x0dbbe6
0dbbb8  LAB_0dbbb8: movb RL4,#0x0
0dbbba  movb [r9+#0x13f],RL4
0dbbbe  mov r8,#0x10
0dbbc2  jmpr cc_UC,0x0dbbe6
0dbbc4  LAB_0dbbc4: movb RL4,[r6]
0dbbc6  addb RL4,#0x1
0dbbc8  movb [r6],RL4
0dbbca  movb RL4,[r6]
0dbbcc  cmpb RL4,0x1e4a
0dbbd0  jmpr cc_C,0x0dbbe6
0dbbd2  mov r4,[r9+#0x10a]
0dbbd6  mov [r9+#0x144],r4
0dbbda  jmpr cc_UC,0x0dbbe6
0dbbdc  LAB_0dbbdc: movb RL4,#0x0
0dbbde  movb [r9+#0x13e],RL4
0dbbe2  movb [r9+#0x13f],RL4
0dbbe6  LAB_0dbbe6: jb 0xfd4a.0x3,0x0dbc5e
0dbbea  mov r4,#0x10
0dbbee  and r4,r8
0dbbf0  shr r4,#0x4
0dbbf2  mov r5,0x65ba
0dbbf6  and r4,#0x1
0dbbf8  shl r4,#0x4
0dbbfa  mov r2,[r5]
0dbbfc  and r2,#0xffef
0dbc00  or r2,r4
0dbc02  shr r4,#0x4
0dbc04  mov [r5],r2
0dbc06  cmp r4,#0x0
0dbc08  jmpr cc_EQ,0x0dbc48
0dbc0a  jmpr cc_UC,0x0dbc0c
0dbc0c  LAB_0dbc0c: mov r4,0x65ba
0dbc10  mov r5,[r4]
0dbc12  jnb r5.0x9,0x0dbc26
0dbc16  jmpr cc_UC,0x0dbc18
0dbc18  LAB_0dbc18: mov r4,#0xf
0dbc1a  and r4,r8
0dbc1c  cmp r4,#0x0
0dbc1e  jmpr cc_NE,0x0dbc26
0dbc20  jmpr cc_UC,0x0dbc22
0dbc22  LAB_0dbc22: movb RL4,#0x0
0dbc24  jmpr cc_UC,0x0dbc44
0dbc26  LAB_0dbc26: mov r4,#0x1
0dbc28  mov [-r0],r4
0dbc2a  mov r12,#0x43
0dbc2e  mov r13,r8
0dbc30  movbz r14,0x1751
0dbc34  movbz r15,0x17a7
0dbc38  calls 0x0ae28c
0dbc3c  add r0,#0x2
0dbc3e  movb RL4,#0x0
0dbc40  bmov r4.0x0,0xff10.0x6
0dbc44  LAB_0dbc44: movbs r4,RL4
0dbc46  jmpr cc_UC,0x0dbc54
0dbc48  LAB_0dbc48: mov r4,0x65ba
0dbc4c  mov r5,[r4]
0dbc4e  shr r5,#0x8
0dbc50  and r5,#0x1
0dbc52  mov r4,r5
0dbc54  LAB_0dbc54: cmp r4,#0x0
0dbc56  bmovn 0xff10.0x6,0xff10.0x3
0dbc5a  bmov 0xfd88.0xf,0xff10.0x6
0dbc5e  LAB_0dbc5e: mov r8,#0x0
0dbc60  jnb 0xfdaa.0xc,0x0dbc7c
0dbc64  jb 0xfd8a.0xc,0x0dbc7c
0dbc68  mov r4,[r9+#0xb8]
0dbc6c  cmp r4,0x21a6
0dbc70  jmpr cc_UGT,0x0dbc78
0dbc72  mov r8,#0x10
0dbc76  jmpr cc_UC,0x0dbc7c
0dbc78  LAB_0dbc78: mov r8,#0x11
0dbc7c  LAB_0dbc7c: jb 0xfd4a.0x3,0x0dbcf4
0dbc80  mov r4,#0x10
0dbc84  and r4,r8
0dbc86  shr r4,#0x4
0dbc88  mov r5,0x65b0
0dbc8c  and r4,#0x1
0dbc8e  shl r4,#0x4
0dbc90  mov r2,[r5]
0dbc92  and r2,#0xffef
0dbc96  or r2,r4
0dbc98  shr r4,#0x4
0dbc9a  mov [r5],r2
0dbc9c  cmp r4,#0x0
0dbc9e  jmpr cc_EQ,0x0dbcde
0dbca0  jmpr cc_UC,0x0dbca2
0dbca2  LAB_0dbca2: mov r4,0x65b0
0dbca6  mov r5,[r4]
0dbca8  jnb r5.0x9,0x0dbcbc
0dbcac  jmpr cc_UC,0x0dbcae
0dbcae  LAB_0dbcae: mov r4,#0xf
0dbcb0  and r4,r8
0dbcb2  cmp r4,#0x0
0dbcb4  jmpr cc_NE,0x0dbcbc
0dbcb6  jmpr cc_UC,0x0dbcb8
0dbcb8  LAB_0dbcb8: movb RL4,#0x0
0dbcba  jmpr cc_UC,0x0dbcda
0dbcbc  LAB_0dbcbc: mov r4,#0x1
0dbcbe  mov [-r0],r4
0dbcc0  mov r12,#0x42
0dbcc4  mov r13,r8
0dbcc6  movbz r14,0x1750
0dbcca  movbz r15,0x17a6
0dbcce  calls 0x0ae28c
0dbcd2  add r0,#0x2
0dbcd4  movb RL4,#0x0
0dbcd6  bmov r4.0x0,0xff10.0x6
0dbcda  LAB_0dbcda: movbs r4,RL4
0dbcdc  jmpr cc_UC,0x0dbcea
0dbcde  LAB_0dbcde: mov r4,0x65b0
0dbce2  mov r5,[r4]
0dbce4  shr r5,#0x8
0dbce6  and r5,#0x1
0dbce8  mov r4,r5
0dbcea  LAB_0dbcea: cmp r4,#0x0
0dbcec  bmovn 0xff10.0x6,0xff10.0x3
0dbcf0  bmov 0xfd8a.0x0,0xff10.0x6
0dbcf4  LAB_0dbcf4: mov r8,#0x0
0dbcf6  jb 0xfd4a.0x3,0x0dbcfc
0dbcfa  bclr 0xfd8a.0x3
0dbcfc  LAB_0dbcfc: jb 0xfdaa.0xc,0x0dbd04
0dbd00  jmpa cc_UC,0x0dbde0
0dbd04  LAB_0dbd04: jnb 0xfd8a.0xa,0x0dbd0c
0dbd08  jmpa cc_UC,0x0dbde0
0dbd0c  LAB_0dbd0c: mov r4,[r9+#0xb6]
0dbd10  and r4,#0x1
0dbd12  cmp r4,#0x0
0dbd14  jmpa cc_EQ,0x0dbde0
0dbd18  mov r4,[r9+#0x12a]
0dbd1c  cmp r4,#0x4
0dbd1e  jmpa cc_NE,0x0dbde0
0dbd22  mov r4,0xd262
0dbd26  cmp r4,0x1fc2
0dbd2a  jmpr cc_UGT,0x0dbd34
0dbd2c  jb 0xfd4a.0x3,0x0dbde0
0dbd30  jb 0xfdf6.0x9,0x0dbde0
0dbd34  LAB_0dbd34: mov r6,r9
0dbd36  add r6,#0x14c
0dbd3a  movb RL4,[r6]
0dbd3c  cmpb RL4,#0xff
0dbd40  jmpr cc_NC,0x0dbd48
0dbd42  movb RL4,[r6]
0dbd44  addb RL4,#0x1
0dbd46  movb [r6],RL4
0dbd48  LAB_0dbd48: mov r7,r9
0dbd4a  add r7,#0x10a
0dbd4e  mov r4,[r7]
0dbd50  mov r1,r9
0dbd52  add r1,#0x142
0dbd56  cmp r4,[r1]
0dbd58  jmpr cc_EQ,0x0dbd64
0dbd5a  mov [r1],[r7]
0dbd5c  jb 0xfd4a.0x3,0x0dbd6a
0dbd60  bset 0xfd8a.0x4
0dbd62  jmpr cc_UC,0x0dbd6a
0dbd64  LAB_0dbd64: jb 0xfd4a.0x3,0x0dbd6a
0dbd68  bclr 0xfd8a.0x4
0dbd6a  LAB_0dbd6a: mov r7,r9
0dbd6c  add r7,#0xb8
0dbd70  mov r4,[r7]
0dbd72  cmp r4,0x2192
0dbd76  jmpr cc_ULE,0x0dbda4
0dbd78  mov r4,[r7]
0dbd7a  cmp r4,0x2196
0dbd7e  jmpr cc_NC,0x0dbda4
0dbd80  mov r7,r9
0dbd82  add r7,#0x13d
0dbd86  movb RL4,[r7]
0dbd88  cmpb RL4,#0xff
0dbd8c  jmpr cc_NC,0x0dbd94
0dbd8e  movb RL4,[r7]
0dbd90  addb RL4,#0x1
0dbd92  movb [r7],RL4
0dbd94  LAB_0dbd94: movb RL4,[r7]
0dbd96  cmpb RL4,0x1e4b
0dbd9a  jmpr cc_C,0x0dbdaa
0dbd9c  jb 0xfd4a.0x3,0x0dbdaa
0dbda0  bset 0xfd8a.0x3
0dbda2  jmpr cc_UC,0x0dbdaa
0dbda4  LAB_0dbda4: movb RL4,#0x0
0dbda6  movb [r9+#0x13d],RL4
0dbdaa  LAB_0dbdaa: movb RL4,[r6]
0dbdac  cmpb RL4,0x1e4b
0dbdb0  jmpr cc_NC,0x0dbdba
0dbdb2  jb 0xfd4a.0x3,0x0dbdf0
0dbdb6  jnb 0xfd8a.0x3,0x0dbdf0
0dbdba  LAB_0dbdba: jb 0xfd4a.0x3,0x0dbdf0
0dbdbe  jnb 0xfd8a.0x4,0x0dbdf0
0dbdc2  mov r4,[r9+#0x10c]
0dbdc6  cmp r4,0x1da2
0dbdca  jmpr cc_ULE,0x0dbdda
0dbdcc  jb 0xfd4a.0x3,0x0dbdda
0dbdd0  jnb 0xfd8a.0x3,0x0dbdda
0dbdd4  mov r8,#0x14
0dbdd8  jmpr cc_UC,0x0dbdf0
0dbdda  LAB_0dbdda: mov r8,#0x10
0dbdde  jmpr cc_UC,0x0dbdf0
0dbde0  LAB_0dbde0: movb RL4,#0x0
0dbde2  movb [r9+#0x13d],RL4
0dbde6  movb [r9+#0x14c],RL4
0dbdea  jb 0xfd4a.0x3,0x0dbdf0
0dbdee  bclr 0xfd8a.0x4
0dbdf0  LAB_0dbdf0: jb 0xfd4a.0x3,0x0dbe68
0dbdf4  mov r4,#0x10
0dbdf8  and r4,r8
0dbdfa  shr r4,#0x4
0dbdfc  mov r5,0x65c4
0dbe00  and r4,#0x1
0dbe02  shl r4,#0x4
0dbe04  mov r2,[r5]
0dbe06  and r2,#0xffef
0dbe0a  or r2,r4
0dbe0c  shr r4,#0x4
0dbe0e  mov [r5],r2
0dbe10  cmp r4,#0x0
0dbe12  jmpr cc_EQ,0x0dbe52
0dbe14  jmpr cc_UC,0x0dbe16
0dbe16  LAB_0dbe16: mov r4,0x65c4
0dbe1a  mov r5,[r4]
0dbe1c  jnb r5.0x9,0x0dbe30
0dbe20  jmpr cc_UC,0x0dbe22
0dbe22  LAB_0dbe22: mov r4,#0xf
0dbe24  and r4,r8
0dbe26  cmp r4,#0x0
0dbe28  jmpr cc_NE,0x0dbe30
0dbe2a  jmpr cc_UC,0x0dbe2c
0dbe2c  LAB_0dbe2c: movb RL4,#0x0
0dbe2e  jmpr cc_UC,0x0dbe4e
0dbe30  LAB_0dbe30: mov r4,#0x1
0dbe32  mov [-r0],r4
0dbe34  mov r12,#0x44
0dbe38  mov r13,r8
0dbe3a  movbz r14,0x1752
0dbe3e  movbz r15,0x17a8
0dbe42  calls 0x0ae28c
0dbe46  add r0,#0x2
0dbe48  movb RL4,#0x0
0dbe4a  bmov r4.0x0,0xff10.0x6
0dbe4e  LAB_0dbe4e: movbs r4,RL4
0dbe50  jmpr cc_UC,0x0dbe5e
0dbe52  LAB_0dbe52: mov r4,0x65c4
0dbe56  mov r5,[r4]
0dbe58  shr r5,#0x8
0dbe5a  and r5,#0x1
0dbe5c  mov r4,r5
0dbe5e  LAB_0dbe5e: cmp r4,#0x0
0dbe60  bmovn 0xff10.0x6,0xff10.0x3
0dbe64  bmov 0xfd8a.0x1,0xff10.0x6
0dbe68  LAB_0dbe68: jnb 0xfdaa.0xc,0x0dbe7c
0dbe6c  jb 0xfd4a.0x3,0x0dbe7c
0dbe70  bcmp 0xfd8a.0x0,0xfd88.0xf
0dbe74  bcmp 0xff10.0x2,0xfd8a.0x1
0dbe78  bmov 0xfd88.0xe,0xff10.0x2
0dbe7c  LAB_0dbe7c: mov r6,[r0+]
0dbe7e  mov r7,[r0+]
0dbe80  mov r8,[r0+]
0dbe82  mov r9,[r0+]
0dbe84  rets
*/
