// lam_o2_front_diag_a @ 0db5e6  (880 bytes)

/* 100 ms (via 0c4a30, bank ptr 0xD008): upstream O2 sensor dynamic/response/bias checks reporting
   DTCs 0x45, 0x46, 0x47 via 0ae28c */

ushort lam_o2_front_diag_a(void)

{
  byte bVar1;
  short sVar2;
  undefined2 uVar3;
  char cVar4;
  ushort uVar5;
  undefined1 uVar6;
  ushort uVar7;
  ushort uVar8;
  
  sVar2 = v_lam_bank_ptr;
  uVar7 = 0;
  uVar5 = v_lam_flags_a;
  if ((uVar5 & 8) == 0) {
    uVar5 = v_vid_o2_flags;
    v_vid_o2_flags = uVar5 & 0xfbff;
  }
  uVar5 = DAT_00fdaa;
  if (((((uVar5 & 0x1000) == 0) || (uVar5 = v_o2_vss_flags, (uVar5 & 0x40) != 0)) ||
      (uVar5 = v_lam_cl_flags, (uVar5 & 1) == 0)) || (uVar5 = v_air_maf_pi_ref, uVar5 < DAT_0f1b94))
  {
    *(undefined1 *)((uint3)(sVar2 + 0x140U & 0x3fff) + 0xf0000) = 0;
    *(undefined1 *)((uint3)(sVar2 + 0x141U & 0x3fff) + 0xf0000) = 0;
    uVar5 = 0;
    *(undefined2 *)((uint3)(sVar2 + 0x148U & 0x3fff) + 0xf0000) = 0;
    uVar8 = v_lam_flags_a;
    if ((uVar8 & 8) == 0) {
      uVar8 = v_vid_o2_flags;
      v_vid_o2_flags = uVar8 & 0xf7ff;
    }
  }
  else {
    uVar8 = sVar2 + 0x148;
    if (*(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) < 0xfff) {
      *(short *)((uint3)(uVar8 & 0x3fff) + 0xf0000) =
           *(short *)((uint3)(uVar8 & 0x3fff) + 0xf0000) + 1;
    }
    uVar5 = v_lam_cl_flags;
    if ((uVar5 & 8) == 0) {
      *(undefined1 *)((uint3)(sVar2 + 0x140U & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(sVar2 + 0x141U & 0x3fff) + 0xf0000) = 0;
      uVar5 = v_lam_flags_a;
      if ((uVar5 & 8) == 0) {
        uVar5 = v_vid_o2_flags;
        v_vid_o2_flags = uVar5 & 0xf7ff;
      }
    }
    else {
      uVar5 = sVar2 + 0x140;
      if (*(byte *)((uint3)(uVar5 & 0x3fff) + 0xf0000) < DAT_0f1e32) {
        *(char *)((uint3)(uVar5 & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(uVar5 & 0x3fff) + 0xf0000) + '\x01';
        *(undefined1 *)((uint3)(sVar2 + 0x141U & 0x3fff) + 0xf0000) = 0;
      }
      else {
        uVar5 = v_lam_flags_a;
        if ((uVar5 & 8) == 0) {
          uVar5 = v_vid_o2_flags;
          v_vid_o2_flags = uVar5 | 0x800;
        }
        uVar5 = v_evap_flags_fd2a;
        if ((uVar5 & 0x1000) == 0) {
          *(undefined1 *)((uint3)(sVar2 + 0x141U & 0x3fff) + 0xf0000) = 0;
        }
        else {
          uVar5 = sVar2 + 0x141;
          if (*(byte *)((uint3)(uVar5 & 0x3fff) + 0xf0000) < DAT_0f1e24) {
            *(char *)((uint3)(uVar5 & 0x3fff) + 0xf0000) =
                 *(char *)((uint3)(uVar5 & 0x3fff) + 0xf0000) + '\x01';
            if (DAT_0f1e24 <= *(byte *)((uint3)(uVar5 & 0x3fff) + 0xf0000)) {
              *(undefined2 *)((uint3)(sVar2 + 0x146U & 0x3fff) + 0xf0000) =
                   *(undefined2 *)((uint3)(sVar2 + 0xe8U & 0x3fff) + 0xf0000);
            }
          }
          else {
            uVar5 = v_lam_flags_a;
            if ((uVar5 & 8) == 0) {
              uVar5 = v_vid_o2_flags;
              v_vid_o2_flags = uVar5 | 0x400;
            }
          }
        }
      }
    }
    uVar5 = *(ushort *)((uint3)(sVar2 + 0x146U & 0x3fff) + 0xf0000);
    if (uVar5 == *(ushort *)(sVar2 + 0xe8)) {
      uVar8 = v_lam_flags_a;
      if ((uVar8 & 8) == 0) {
        uVar8 = v_o2_vss_flags;
        v_o2_vss_flags = uVar8 & 0xfffb;
      }
    }
    else {
      *(undefined2 *)((uint3)(sVar2 + 0x146U & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)((ushort)(sVar2 + 0xe8) & 0x3fff) + 0xf0000);
      uVar5 = v_lam_flags_a;
      if ((uVar5 & 8) == 0) {
        uVar5 = v_o2_vss_flags;
        v_o2_vss_flags = uVar5 | 4;
      }
      uVar5 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000);
      if ((DAT_0f1e4c < uVar5) &&
         (((uVar8 = v_lam_flags_a, (uVar8 & 8) == 0 &&
           (uVar8 = v_vid_o2_flags, (uVar8 & 0x400) != 0)) ||
          (cVar4 = *(char *)((uint3)(sVar2 + 0x140U & 0x3fff) + 0xf0000),
          uVar5 = CONCAT11((char)(uVar5 >> 8),cVar4), cVar4 == '\0')))) {
        uVar5 = *(ushort *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000);
        if ((uVar5 < DAT_0f21c6) &&
           (uVar5 = *(ushort *)((uint3)(sVar2 + 0xeaU & 0x3fff) + 0xf0000), uVar5 < DAT_0f1daa)) {
          uVar7 = 0x12;
        }
        else {
          uVar7 = v_lam_flags_a;
          if (((uVar7 & 8) != 0) ||
             (uVar5 = (ushort)PTR_DAT_0925d8,
             *(char *)((uint3)((ushort)PTR_DAT_0925d8 + 3 & 0x3fff) + 0xf0000) == '\0')) {
            uVar5 = uVar5 & 0xff00;
            *(undefined1 *)((uint3)(sVar2 + 0x140U & 0x3fff) + 0xf0000) = 0;
            *(undefined1 *)((uint3)(sVar2 + 0x141U & 0x3fff) + 0xf0000) = 0;
            uVar7 = v_lam_flags_a;
            if ((uVar7 & 8) == 0) {
              uVar7 = v_vid_o2_flags;
              v_vid_o2_flags = uVar7 & 0xf7ff;
            }
          }
          uVar7 = 0x10;
        }
      }
    }
  }
  uVar8 = v_lam_flags_a;
  if ((uVar8 & 8) == 0) {
    *(ushort *)((uint3)((ushort)PTR_DAT_0925d8 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0925d8 & 0x3fff) + 0xf0000) & 0xffef |
         (uVar7 >> 4) << 4;
    if ((uVar7 >> 4 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_0925d8 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((uVar7 & 0xf) != 0)))) {
      obd_fault_report_deb(0x46,uVar7,DAT_0f1754,DAT_0f17aa,1);
    }
    uVar5 = 0;
    uVar7 = PSW;
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar8 = PSW;
    uVar7 = v_vid_o2_flags;
    v_vid_o2_flags = uVar7 & 0xfdff | ((uVar8 & 0x40) >> 6) << 9;
  }
  uVar8 = 0;
  uVar7 = DAT_00fdaa;
  if (((uVar7 & 0x1000) != 0) && (uVar7 = v_o2_vss_flags, (uVar7 & 0x80) == 0)) {
    uVar5 = *(ushort *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000);
    if (DAT_0f21c4 < uVar5) {
      uVar8 = 0x11;
    }
    else {
      uVar8 = 0x10;
    }
  }
  uVar7 = v_lam_flags_a;
  if ((uVar7 & 8) == 0) {
    *(ushort *)((uint3)((ushort)PTR_DAT_0925ce & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0925ce & 0x3fff) + 0xf0000) & 0xffef |
         (uVar8 >> 4) << 4;
    if ((uVar8 >> 4 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_0925ce & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((uVar8 & 0xf) != 0)))) {
      obd_fault_report_deb(0x45,uVar8,DAT_0f1753,DAT_0f17a9,1);
    }
    uVar5 = 0;
    uVar7 = PSW;
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar8 = PSW;
    uVar7 = v_vid_o2_flags;
    v_vid_o2_flags = uVar7 & 0xefff | ((uVar8 & 0x40) >> 6) << 0xc;
  }
  uVar8 = 0;
  uVar7 = DAT_00fdaa;
  if (((((uVar7 & 0x1000) == 0) || (uVar7 = v_o2_vss_flags, (uVar7 & 0x20) != 0)) ||
      (uVar7 = v_lam_cl_flags, (uVar7 & 1) == 0)) ||
     ((uVar7 = v_lam_flags_a, (uVar7 & 8) != 0 || (uVar5 = v_lam_htr1_state, uVar5 != 4)))) {
    uVar5 = uVar5 & 0xff00;
    *(undefined1 *)((uint3)(sVar2 + 0x13cU & 0x3fff) + 0xf0000) = 0;
  }
  else if (*(short *)((uint3)(sVar2 + 0x14aU & 0x3fff) + 0xf0000) == *(short *)(sVar2 + 0xe8)) {
    uVar5 = 4;
  }
  else {
    *(undefined2 *)((uint3)(sVar2 + 0x14aU & 0x3fff) + 0xf0000) =
         *(undefined2 *)((uint3)((ushort)(sVar2 + 0xe8) & 0x3fff) + 0xf0000);
    uVar5 = *(ushort *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000);
    if (((DAT_0f21c0 < uVar5) &&
        (uVar5 = *(ushort *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000), uVar5 < DAT_0f21c2)) &&
       (uVar5 = *(ushort *)((uint3)(sVar2 + 0xeaU & 0x3fff) + 0xf0000), DAT_0f1dac < uVar5)) {
      uVar7 = sVar2 + 0x13c;
      bVar1 = *(byte *)((uint3)(uVar7 & 0x3fff) + 0xf0000);
      uVar6 = (undefined1)(uVar5 >> 8);
      uVar5 = CONCAT11(uVar6,bVar1);
      if (bVar1 < DAT_0f1902) {
        cVar4 = *(char *)((uint3)(uVar7 & 0x3fff) + 0xf0000) + '\x01';
        uVar5 = CONCAT11(uVar6,cVar4);
        *(char *)((uint3)(uVar7 & 0x3fff) + 0xf0000) = cVar4;
        uVar8 = 0x10;
      }
      else {
        uVar8 = 0x14;
      }
    }
    else {
      uVar5 = uVar5 & 0xff00;
      *(undefined1 *)((uint3)(sVar2 + 0x13cU & 0x3fff) + 0xf0000) = 0;
      uVar8 = 0x10;
    }
  }
  uVar7 = v_lam_flags_a;
  if ((uVar7 & 8) == 0) {
    *(ushort *)((uint3)((ushort)PTR_DAT_0925e2 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0925e2 & 0x3fff) + 0xf0000) & 0xffef |
         (uVar8 >> 4) << 4;
    if (uVar8 >> 4 == 0) {
      uVar5 = *(ushort *)((uint3)((ushort)PTR_DAT_0925e2 & 0x3fff) + 0xf0000) >> 8 & 1;
    }
    else {
      if (((*(ushort *)((uint3)((ushort)PTR_DAT_0925e2 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
         ((uVar8 & 0xf) != 0)) {
        obd_fault_report_deb(0x47,uVar8,DAT_0f1755,DAT_0f17ab,1);
        uVar5 = PSW;
        cVar4 = (char)((uVar5 & 0x40) >> 6);
      }
      else {
        cVar4 = '\0';
      }
      uVar5 = (ushort)cVar4;
    }
    uVar3 = PSW;
    uVar7 = PSW;
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar3 = v_vid_o2_flags;
    uVar8 = PSW;
    uVar7 = v_vid_o2_flags;
    v_vid_o2_flags = uVar7 & 0xdfff | ((uVar8 & 0x40) >> 6) << 0xd;
  }
  uVar7 = DAT_00fdaa;
  if (((uVar7 & 0x1000) != 0) && (uVar7 = v_lam_flags_a, (uVar7 & 8) == 0)) {
    uVar3 = v_vid_o2_flags;
    uVar3 = v_vid_o2_flags;
    uVar3 = PSW;
    uVar3 = v_vid_o2_flags;
    uVar3 = v_vid_o2_flags;
    uVar8 = PSW;
    uVar7 = v_vid_o2_flags;
    v_vid_o2_flags = uVar7 & 0xfeff | ((uVar8 & 4) >> 2) << 8;
  }
  return uVar5;
}


/* ---- disassembly ----
0db5e6  mov [-r0],r9
0db5e8  mov [-r0],r8
0db5ea  mov [-r0],r7
0db5ec  mov [-r0],r6
0db5ee  mov r9,0xd008
0db5f2  mov r8,#0x0
0db5f4  jb 0xfd4a.0x3,0x0db5fa
0db5f8  bclr 0xfd88.0xa
0db5fa  LAB_0db5fa: jb 0xfdaa.0xc,0x0db602
0db5fe  jmpa cc_UC,0x0db71c
0db602  LAB_0db602: jnb 0xfd8a.0x6,0x0db60a
0db606  jmpa cc_UC,0x0db71c
0db60a  LAB_0db60a: jb 0xfdae.0x0,0x0db612
0db60e  jmpa cc_UC,0x0db71c
0db612  LAB_0db612: mov r4,0xd0da
0db616  cmp r4,0x1b94
0db61a  jmpa cc_C,0x0db71c
0db61e  mov r6,r9
0db620  add r6,#0x148
0db624  mov r5,[r6]
0db626  cmp r5,#0xfff
0db62a  jmpr cc_NC,0x0db632
0db62c  mov r5,[r6]
0db62e  add r5,#0x1
0db630  mov [r6],r5
0db632  LAB_0db632: jnb 0xfdae.0x3,0x0db692
0db636  mov r7,r9
0db638  add r7,#0x140
0db63c  movb RL4,[r7]
0db63e  cmpb RL4,0x1e32
0db642  jmpr cc_C,0x0db684
0db644  jb 0xfd4a.0x3,0x0db64a
0db648  bset 0xfd88.0xb
0db64a  LAB_0db64a: jnb 0xfd2a.0xc,0x0db67c
0db64e  mov r1,r9
0db650  add r1,#0x141
0db654  movb RL4,[r1]
0db656  cmpb RL4,0x1e24
0db65a  jmpr cc_C,0x0db664
0db65c  jb 0xfd4a.0x3,0x0db6a2
0db660  bset 0xfd88.0xa
0db662  jmpr cc_UC,0x0db6a2
0db664  LAB_0db664: movb RL4,[r1]
0db666  addb RL4,#0x1
0db668  movb [r1],RL4
0db66a  movb RL4,[r1]
0db66c  cmpb RL4,0x1e24
0db670  jmpr cc_C,0x0db6a2
0db672  mov r4,[r9+#0xe8]
0db676  mov [r9+#0x146],r4
0db67a  jmpr cc_UC,0x0db6a2
0db67c  LAB_0db67c: movb RL4,#0x0
0db67e  movb [r9+#0x141],RL4
0db682  jmpr cc_UC,0x0db6a2
0db684  LAB_0db684: movb RL4,[r7]
0db686  addb RL4,#0x1
0db688  movb [r7],RL4
0db68a  movb RL4,#0x0
0db68c  movb [r9+#0x141],RL4
0db690  jmpr cc_UC,0x0db6a2
0db692  LAB_0db692: movb RL4,#0x0
0db694  movb [r9+#0x140],RL4
0db698  movb [r9+#0x141],RL4
0db69c  jb 0xfd4a.0x3,0x0db6a2
0db6a0  bclr 0xfd88.0xb
0db6a2  LAB_0db6a2: mov r7,r9
0db6a4  add r7,#0x146
0db6a8  mov r4,[r7]
0db6aa  mov r1,r9
0db6ac  add r1,#0xe8
0db6b0  cmp r4,[r1]
0db6b2  jmpr cc_EQ,0x0db714
0db6b4  mov [r7],[r1]
0db6b6  jb 0xfd4a.0x3,0x0db6bc
0db6ba  bset 0xfd8a.0x2
0db6bc  LAB_0db6bc: mov r4,[r6]
0db6be  cmp r4,0x1e4c
0db6c2  jmpr cc_ULE,0x0db732
0db6c4  jb 0xfd4a.0x3,0x0db6cc
0db6c8  jb 0xfd88.0xa,0x0db6d4
0db6cc  LAB_0db6cc: movb RL4,[r9+#0x140]
0db6d0  cmpb RL4,#0x0
0db6d2  jmpr cc_NE,0x0db732
0db6d4  LAB_0db6d4: mov r4,[r9+#0x84]
0db6d8  cmp r4,0x21c6
0db6dc  jmpr cc_NC,0x0db6ee
0db6de  mov r4,[r9+#0xea]
0db6e2  cmp r4,0x1daa
0db6e6  jmpr cc_NC,0x0db6ee
0db6e8  mov r8,#0x12
0db6ec  jmpr cc_UC,0x0db732
0db6ee  LAB_0db6ee: jb 0xfd4a.0x3,0x0db6fe
0db6f2  mov r4,0x65d8
0db6f6  movb RL5,[r4+#0x3]
0db6fa  cmpb RL5,#0x0
0db6fc  jmpr cc_NE,0x0db70e
0db6fe  LAB_0db6fe: movb RL4,#0x0
0db700  movb [r9+#0x140],RL4
0db704  movb [r9+#0x141],RL4
0db708  jb 0xfd4a.0x3,0x0db70e
0db70c  bclr 0xfd88.0xb
0db70e  LAB_0db70e: mov r8,#0x10
0db712  jmpr cc_UC,0x0db732
0db714  LAB_0db714: jb 0xfd4a.0x3,0x0db732
0db718  bclr 0xfd8a.0x2
0db71a  jmpr cc_UC,0x0db732
0db71c  LAB_0db71c: movb RL4,#0x0
0db71e  movb [r9+#0x140],RL4
0db722  movb [r9+#0x141],RL4
0db726  mov r4,#0x0
0db728  mov [r9+#0x148],r4
0db72c  jb 0xfd4a.0x3,0x0db732
0db730  bclr 0xfd88.0xb
0db732  LAB_0db732: jb 0xfd4a.0x3,0x0db7aa
0db736  mov r4,#0x10
0db73a  and r4,r8
0db73c  shr r4,#0x4
0db73e  mov r5,0x65d8
0db742  and r4,#0x1
0db744  shl r4,#0x4
0db746  mov r2,[r5]
0db748  and r2,#0xffef
0db74c  or r2,r4
0db74e  shr r4,#0x4
0db750  mov [r5],r2
0db752  cmp r4,#0x0
0db754  jmpr cc_EQ,0x0db794
0db756  jmpr cc_UC,0x0db758
0db758  LAB_0db758: mov r4,0x65d8
0db75c  mov r5,[r4]
0db75e  jnb r5.0x9,0x0db772
0db762  jmpr cc_UC,0x0db764
0db764  LAB_0db764: mov r4,#0xf
0db766  and r4,r8
0db768  cmp r4,#0x0
0db76a  jmpr cc_NE,0x0db772
0db76c  jmpr cc_UC,0x0db76e
0db76e  LAB_0db76e: movb RL4,#0x0
0db770  jmpr cc_UC,0x0db790
0db772  LAB_0db772: mov r4,#0x1
0db774  mov [-r0],r4
0db776  mov r12,#0x46
0db77a  mov r13,r8
0db77c  movbz r14,0x1754
0db780  movbz r15,0x17aa
0db784  calls 0x0ae28c
0db788  add r0,#0x2
0db78a  movb RL4,#0x0
0db78c  bmov r4.0x0,0xff10.0x6
0db790  LAB_0db790: movbs r4,RL4
0db792  jmpr cc_UC,0x0db7a0
0db794  LAB_0db794: mov r4,0x65d8
0db798  mov r5,[r4]
0db79a  shr r5,#0x8
0db79c  and r5,#0x1
0db79e  mov r4,r5
0db7a0  LAB_0db7a0: cmp r4,#0x0
0db7a2  bmovn 0xff10.0x6,0xff10.0x3
0db7a6  bmov 0xfd88.0x9,0xff10.0x6
0db7aa  LAB_0db7aa: mov r8,#0x0
0db7ac  jnb 0xfdaa.0xc,0x0db7c8
0db7b0  jb 0xfd8a.0x7,0x0db7c8
0db7b4  mov r4,[r9+#0x84]
0db7b8  cmp r4,0x21c4
0db7bc  jmpr cc_UGT,0x0db7c4
0db7be  mov r8,#0x10
0db7c2  jmpr cc_UC,0x0db7c8
0db7c4  LAB_0db7c4: mov r8,#0x11
0db7c8  LAB_0db7c8: jb 0xfd4a.0x3,0x0db840
0db7cc  mov r4,#0x10
0db7d0  and r4,r8
0db7d2  shr r4,#0x4
0db7d4  mov r5,0x65ce
0db7d8  and r4,#0x1
0db7da  shl r4,#0x4
0db7dc  mov r2,[r5]
0db7de  and r2,#0xffef
0db7e2  or r2,r4
0db7e4  shr r4,#0x4
0db7e6  mov [r5],r2
0db7e8  cmp r4,#0x0
0db7ea  jmpr cc_EQ,0x0db82a
0db7ec  jmpr cc_UC,0x0db7ee
0db7ee  LAB_0db7ee: mov r4,0x65ce
0db7f2  mov r5,[r4]
0db7f4  jnb r5.0x9,0x0db808
0db7f8  jmpr cc_UC,0x0db7fa
0db7fa  LAB_0db7fa: mov r4,#0xf
0db7fc  and r4,r8
0db7fe  cmp r4,#0x0
0db800  jmpr cc_NE,0x0db808
0db802  jmpr cc_UC,0x0db804
0db804  LAB_0db804: movb RL4,#0x0
0db806  jmpr cc_UC,0x0db826
0db808  LAB_0db808: mov r4,#0x1
0db80a  mov [-r0],r4
0db80c  mov r12,#0x45
0db810  mov r13,r8
0db812  movbz r14,0x1753
0db816  movbz r15,0x17a9
0db81a  calls 0x0ae28c
0db81e  add r0,#0x2
0db820  movb RL4,#0x0
0db822  bmov r4.0x0,0xff10.0x6
0db826  LAB_0db826: movbs r4,RL4
0db828  jmpr cc_UC,0x0db836
0db82a  LAB_0db82a: mov r4,0x65ce
0db82e  mov r5,[r4]
0db830  shr r5,#0x8
0db832  and r5,#0x1
0db834  mov r4,r5
0db836  LAB_0db836: cmp r4,#0x0
0db838  bmovn 0xff10.0x6,0xff10.0x3
0db83c  bmov 0xfd88.0xc,0xff10.0x6
0db840  LAB_0db840: mov r8,#0x0
0db842  jnb 0xfdaa.0xc,0x0db8ba
0db846  jb 0xfd8a.0x5,0x0db8ba
0db84a  jnb 0xfdae.0x0,0x0db8ba
0db84e  jb 0xfd4a.0x3,0x0db8ba
0db852  mov r4,0xd03a
0db856  cmp r4,#0x4
0db858  jmpr cc_NE,0x0db8ba
0db85a  mov r6,r9
0db85c  add r6,#0x14a
0db860  mov r5,[r6]
0db862  mov r1,r9
0db864  add r1,#0xe8
0db868  cmp r5,[r1]
0db86a  jmpr cc_EQ,0x0db8c0
0db86c  mov [r6],[r1]
0db86e  mov r6,r9
0db870  add r6,#0x84
0db874  mov r4,[r6]
0db876  cmp r4,0x21c0
0db87a  jmpr cc_ULE,0x0db8ae
0db87c  mov r4,[r6]
0db87e  cmp r4,0x21c2
0db882  jmpr cc_NC,0x0db8ae
0db884  mov r4,[r9+#0xea]
0db888  cmp r4,0x1dac
0db88c  jmpr cc_ULE,0x0db8ae
0db88e  mov r6,r9
0db890  add r6,#0x13c
0db894  movb RL4,[r6]
0db896  cmpb RL4,0x1902
0db89a  jmpr cc_C,0x0db8a2
0db89c  mov r8,#0x14
0db8a0  jmpr cc_UC,0x0db8c0
0db8a2  LAB_0db8a2: movb RL4,[r6]
0db8a4  addb RL4,#0x1
0db8a6  movb [r6],RL4
0db8a8  mov r8,#0x10
0db8ac  jmpr cc_UC,0x0db8c0
0db8ae  LAB_0db8ae: movb RL4,#0x0
0db8b0  movb [r9+#0x13c],RL4
0db8b4  mov r8,#0x10
0db8b8  jmpr cc_UC,0x0db8c0
0db8ba  LAB_0db8ba: movb RL4,#0x0
0db8bc  movb [r9+#0x13c],RL4
0db8c0  LAB_0db8c0: jb 0xfd4a.0x3,0x0db938
0db8c4  mov r4,#0x10
0db8c8  and r4,r8
0db8ca  shr r4,#0x4
0db8cc  mov r5,0x65e2
0db8d0  and r4,#0x1
0db8d2  shl r4,#0x4
0db8d4  mov r2,[r5]
0db8d6  and r2,#0xffef
0db8da  or r2,r4
0db8dc  shr r4,#0x4
0db8de  mov [r5],r2
0db8e0  cmp r4,#0x0
0db8e2  jmpr cc_EQ,0x0db922
0db8e4  jmpr cc_UC,0x0db8e6
0db8e6  LAB_0db8e6: mov r4,0x65e2
0db8ea  mov r5,[r4]
0db8ec  jnb r5.0x9,0x0db900
0db8f0  jmpr cc_UC,0x0db8f2
0db8f2  LAB_0db8f2: mov r4,#0xf
0db8f4  and r4,r8
0db8f6  cmp r4,#0x0
0db8f8  jmpr cc_NE,0x0db900
0db8fa  jmpr cc_UC,0x0db8fc
0db8fc  LAB_0db8fc: movb RL4,#0x0
0db8fe  jmpr cc_UC,0x0db91e
0db900  LAB_0db900: mov r4,#0x1
0db902  mov [-r0],r4
0db904  mov r12,#0x47
0db908  mov r13,r8
0db90a  movbz r14,0x1755
0db90e  movbz r15,0x17ab
0db912  calls 0x0ae28c
0db916  add r0,#0x2
0db918  movb RL4,#0x0
0db91a  bmov r4.0x0,0xff10.0x6
0db91e  LAB_0db91e: movbs r4,RL4
0db920  jmpr cc_UC,0x0db92e
0db922  LAB_0db922: mov r4,0x65e2
0db926  mov r5,[r4]
0db928  shr r5,#0x8
0db92a  and r5,#0x1
0db92c  mov r4,r5
0db92e  LAB_0db92e: cmp r4,#0x0
0db930  bmovn 0xff10.0x6,0xff10.0x3
0db934  bmov 0xfd88.0xd,0xff10.0x6
0db938  LAB_0db938: jnb 0xfdaa.0xc,0x0db94c
0db93c  jb 0xfd4a.0x3,0x0db94c
0db940  bcmp 0xfd88.0xc,0xfd88.0x9
0db944  bcmp 0xff10.0x2,0xfd88.0xd
0db948  bmov 0xfd88.0x8,0xff10.0x2
0db94c  LAB_0db94c: mov r6,[r0+]
0db94e  mov r7,[r0+]
0db950  mov r8,[r0+]
0db952  mov r9,[r0+]
0db954  rets
*/
