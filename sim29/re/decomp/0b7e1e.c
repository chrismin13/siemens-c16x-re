// inj_stage_diag @ 0b7e1e  (1322 bytes)

/* 4-cylinder injector output-stage open/short-GND/short-Batt diagnostic (P0201-P0204): reads
   0xF858..60 & 0xF54A, reports DTCs via 0x0AE28C (0xF1728/F177E) */

void inj_stage_diag(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  inj_stage_diag_inh_upd();
  uVar2 = v_inj_cut_flags;
  if ((((uVar2 & 0x8000) == 0) && (uVar2 = DAT_00fdaa, (uVar2 & 0x4000) != 0)) &&
     (bVar1 = v_ubatt, DAT_0f2151 < bVar1)) {
    uVar2 = v_inj_cut_flags;
    v_inj_cut_flags = uVar2 | 0x2000;
  }
  else {
    uVar2 = v_inj_cut_flags;
    v_inj_cut_flags = uVar2 & 0xdfff;
  }
  uVar2 = v_eng_state_flags;
  if ((((uVar2 & 0x100) == 0) &&
      ((uVar2 = v_eng_state_flags, (uVar2 & 0x4000) == 0 || (bVar1 = v_rpm_u8, bVar1 < DAT_0f1c94)))
      ) && (uVar2 = v_inj_cut_flags, (uVar2 & 0x10) == 0)) {
    uVar2 = v_inj_cut_flags;
    v_inj_cut_flags = uVar2 | 0x4000;
  }
  else {
    uVar2 = v_inj_cut_flags;
    v_inj_cut_flags = uVar2 & 0xbfff;
  }
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar4 = PSW;
  uVar2 = DAT_00f860;
  if ((uVar2 & 0x100) == 0) {
    uVar2 = v_inj_cut_flags;
    if (((uVar2 & 0x2000) == 0) ||
       (((uVar2 = v_inj_cut_flags, (uVar2 & 0x4000) == 0 || ((DAT_00f54a & 1) == 0)) &&
        ((uVar4 & 0x40) == 0)))) {
      uVar2 = DAT_00f858;
      DAT_00f858 = uVar2 & 0xfeff;
      uVar2 = DAT_00f85a;
      DAT_00f85a = uVar2 & 0xfeff;
      uVar2 = DAT_00f85c;
      DAT_00f85c = uVar2 & 0xfeff;
      uVar4 = 0;
    }
    else {
      uVar4 = 0x10;
      uVar2 = DAT_00f85e;
      if ((uVar2 & 0x100) != 0) {
        uVar2 = DAT_00f858;
        if ((uVar2 & 0x100) == 0) {
          uVar2 = DAT_00f85a;
          if ((uVar2 & 0x100) == 0) {
            uVar2 = DAT_00f85c;
            if ((uVar2 & 0x100) != 0) {
              uVar4 = 0x14;
              uVar2 = DAT_00f85c;
              DAT_00f85c = uVar2 & 0xfeff;
            }
          }
          else {
            uVar4 = 0x12;
            uVar2 = DAT_00f85a;
            DAT_00f85a = uVar2 & 0xfeff;
          }
        }
        else {
          uVar4 = 0x11;
          uVar2 = DAT_00f858;
          DAT_00f858 = uVar2 & 0xfeff;
        }
      }
    }
  }
  else {
    uVar4 = 0;
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_0926fa & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0926fa & 0x3fff) + 0xf0000) & 0xffef | (uVar4 >> 4) << 4;
  if ((uVar4 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_0926fa & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar4 & 0xf) != 0)))) {
    obd_fault_report_deb(99,uVar4,DAT_0f1728,DAT_0f177e,1);
  }
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar4 = PSW;
  uVar2 = v_inj_cut_flags;
  v_inj_cut_flags = uVar2 & 0xfeff | ((uVar4 & 0x40) >> 6) << 8;
  DAT_00e193 = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_0926fa & 0x3fff) + 0xf0000) & 0xf;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar4 = PSW;
  uVar2 = DAT_00f860;
  if ((uVar2 & 0x1000) == 0) {
    uVar2 = v_inj_cut_flags;
    if (((uVar2 & 0x2000) == 0) ||
       (((uVar2 = v_inj_cut_flags, (uVar2 & 0x4000) == 0 || ((DAT_00f54a & 2) == 0)) &&
        ((uVar4 & 0x40) == 0)))) {
      uVar2 = DAT_00f858;
      DAT_00f858 = uVar2 & 0xefff;
      uVar2 = DAT_00f85a;
      DAT_00f85a = uVar2 & 0xefff;
      uVar2 = DAT_00f85c;
      DAT_00f85c = uVar2 & 0xefff;
      uVar4 = 0;
    }
    else {
      uVar4 = 0x10;
      uVar2 = DAT_00f85e;
      if ((uVar2 & 0x1000) != 0) {
        uVar2 = DAT_00f858;
        if ((uVar2 & 0x1000) == 0) {
          uVar2 = DAT_00f85a;
          if ((uVar2 & 0x1000) == 0) {
            uVar2 = DAT_00f85c;
            if ((uVar2 & 0x1000) != 0) {
              uVar4 = 0x14;
              uVar2 = DAT_00f85c;
              DAT_00f85c = uVar2 & 0xefff;
            }
          }
          else {
            uVar4 = 0x12;
            uVar2 = DAT_00f85a;
            DAT_00f85a = uVar2 & 0xefff;
          }
        }
        else {
          uVar4 = 0x11;
          uVar2 = DAT_00f858;
          DAT_00f858 = uVar2 & 0xefff;
        }
      }
    }
  }
  else {
    uVar4 = 0;
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_092704 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092704 & 0x3fff) + 0xf0000) & 0xffef | (uVar4 >> 4) << 4;
  if ((uVar4 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092704 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar4 & 0xf) != 0)))) {
    obd_fault_report_deb(100,uVar4,DAT_0f1728,DAT_0f177e,1);
  }
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar4 = PSW;
  uVar2 = v_inj_cut_flags;
  v_inj_cut_flags = uVar2 & 0xfdff | ((uVar4 & 0x40) >> 6) << 9;
  DAT_00e194 = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_092704 & 0x3fff) + 0xf0000) & 0xf;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar4 = PSW;
  uVar2 = DAT_00f860;
  if ((uVar2 & 0x4000) == 0) {
    uVar2 = v_inj_cut_flags;
    if (((uVar2 & 0x2000) == 0) ||
       (((uVar2 = v_inj_cut_flags, (uVar2 & 0x4000) == 0 || ((DAT_00f54a & 4) == 0)) &&
        ((uVar4 & 0x40) == 0)))) {
      uVar2 = DAT_00f858;
      DAT_00f858 = uVar2 & 0xbfff;
      uVar2 = DAT_00f85a;
      DAT_00f85a = uVar2 & 0xbfff;
      uVar2 = DAT_00f85c;
      DAT_00f85c = uVar2 & 0xbfff;
      uVar4 = 0;
    }
    else {
      uVar4 = 0x10;
      uVar2 = DAT_00f85e;
      if ((uVar2 & 0x4000) != 0) {
        uVar2 = DAT_00f858;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00f85a;
          if ((uVar2 & 0x4000) == 0) {
            uVar2 = DAT_00f85c;
            if ((uVar2 & 0x4000) != 0) {
              uVar4 = 0x14;
              uVar2 = DAT_00f85c;
              DAT_00f85c = uVar2 & 0xbfff;
            }
          }
          else {
            uVar4 = 0x12;
            uVar2 = DAT_00f85a;
            DAT_00f85a = uVar2 & 0xbfff;
          }
        }
        else {
          uVar4 = 0x11;
          uVar2 = DAT_00f858;
          DAT_00f858 = uVar2 & 0xbfff;
        }
      }
    }
  }
  else {
    uVar4 = 0;
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_09270e & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09270e & 0x3fff) + 0xf0000) & 0xffef | (uVar4 >> 4) << 4;
  if ((uVar4 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_09270e & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar4 & 0xf) != 0)))) {
    obd_fault_report_deb(0x65,uVar4,DAT_0f1728,DAT_0f177e,1);
  }
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar4 = PSW;
  uVar2 = v_inj_cut_flags;
  v_inj_cut_flags = uVar2 & 0xfbff | ((uVar4 & 0x40) >> 6) << 10;
  DAT_00e195 = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_09270e & 0x3fff) + 0xf0000) & 0xf;
  uVar2 = v_inj_cut_flags;
  if ((((uVar2 & 0x100) == 0) && (uVar2 = v_inj_cut_flags, (uVar2 & 0x200) == 0)) &&
     (uVar2 = v_inj_cut_flags, (uVar2 & 0x400) == 0)) {
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf;
  }
  else {
    uVar2 = PSW;
    PSW = uVar2 | 0x40;
  }
  uVar4 = PSW;
  uVar2 = v_inj_cut_flags;
  v_inj_cut_flags = uVar2 & 0xefff | ((uVar4 & 0x40) >> 6) << 0xc;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar4 = PSW;
  uVar2 = DAT_00f860;
  if ((uVar2 & 0x400) == 0) {
    uVar2 = v_inj_cut_flags;
    if (((uVar2 & 0x2000) == 0) ||
       (((uVar2 = v_inj_cut_flags, (uVar2 & 0x4000) == 0 || ((DAT_00f54a & 8) == 0)) &&
        ((uVar4 & 0x40) == 0)))) {
      uVar2 = DAT_00f858;
      DAT_00f858 = uVar2 & 0xfbff;
      uVar2 = DAT_00f85a;
      DAT_00f85a = uVar2 & 0xfbff;
      uVar2 = DAT_00f85c;
      DAT_00f85c = uVar2 & 0xfbff;
      uVar4 = 0;
    }
    else {
      uVar4 = 0x10;
      uVar2 = DAT_00f85e;
      if ((uVar2 & 0x400) != 0) {
        uVar2 = DAT_00f858;
        if ((uVar2 & 0x400) == 0) {
          uVar2 = DAT_00f85a;
          if ((uVar2 & 0x400) == 0) {
            uVar2 = DAT_00f85c;
            if ((uVar2 & 0x400) != 0) {
              uVar4 = 0x14;
              uVar2 = DAT_00f85c;
              DAT_00f85c = uVar2 & 0xfbff;
            }
          }
          else {
            uVar4 = 0x12;
            uVar2 = DAT_00f85a;
            DAT_00f85a = uVar2 & 0xfbff;
          }
        }
        else {
          uVar4 = 0x11;
          uVar2 = DAT_00f858;
          DAT_00f858 = uVar2 & 0xfbff;
        }
      }
    }
  }
  else {
    uVar4 = 0;
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_092718 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092718 & 0x3fff) + 0xf0000) & 0xffef | (uVar4 >> 4) << 4;
  if ((uVar4 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092718 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar4 & 0xf) != 0)))) {
    obd_fault_report_deb(0x66,uVar4,DAT_0f1728,DAT_0f177e,1);
    uVar3 = PSW;
  }
  uVar3 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar3 = v_inj_cut_flags;
  uVar4 = PSW;
  uVar2 = v_inj_cut_flags;
  v_inj_cut_flags = uVar2 & 0xf7ff | ((uVar4 & 0x40) >> 6) << 0xb;
  DAT_00e196 = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_092718 & 0x3fff) + 0xf0000) & 0xf;
  uVar2 = v_inj_cut_flags;
  if (((uVar2 & 0x1000) == 0) && (uVar2 = v_inj_cut_flags, (uVar2 & 0x800) == 0)) {
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf;
  }
  else {
    uVar2 = PSW;
    PSW = uVar2 | 0x40;
  }
  uVar3 = v_inj_cut_flags;
  uVar4 = PSW;
  uVar2 = v_inj_cut_flags;
  v_inj_cut_flags = uVar2 & 0xefff | ((uVar4 & 0x40) >> 6) << 0xc;
  return;
}


/* ---- disassembly ----
0b7e1e  mov [-r0],r9
0b7e20  mov [-r0],r8
0b7e22  mov [-r0],r7
0b7e24  calls 0x0affd2
0b7e28  jb 0xfd3e.0xf,0x0b7e3e
0b7e2c  jnb 0xfdaa.0xe,0x0b7e3e
0b7e30  movb RL4,0xe382
0b7e34  cmpb RL4,0x2151
0b7e38  jmpr cc_ULE,0x0b7e3e
0b7e3a  bset 0xfd3e.0xd
0b7e3c  jmpr cc_UC,0x0b7e40
0b7e3e  LAB_0b7e3e: bclr 0xfd3e.0xd
0b7e40  LAB_0b7e40: jb 0xfd30.0x8,0x0b7e5a
0b7e44  jnb 0xfd30.0xe,0x0b7e52
0b7e48  movb RL4,0xe2c0
0b7e4c  cmpb RL4,0x1c94
0b7e50  jmpr cc_NC,0x0b7e5a
0b7e52  LAB_0b7e52: jb 0xfd3e.0x4,0x0b7e5a
0b7e56  bset 0xfd3e.0xe
0b7e58  jmpr cc_UC,0x0b7e5c
0b7e5a  LAB_0b7e5a: bclr 0xfd3e.0xe
0b7e5c  LAB_0b7e5c: mov r4,0xca96
0b7e60  shr r4,#0x7
0b7e62  and r4,#0x1
0b7e64  cmp r4,#0x0
0b7e66  bmovn 0xff10.0x6,0xff10.0x3
0b7e6a  bmov r9.0x0,0xff10.0x6
0b7e6e  mov r4,0xf860
0b7e72  and r4,#0x100
0b7e76  cmp r4,#0x0
0b7e78  jmpr cc_NE,0x0b7f02
0b7e7a  jnb 0xfd3e.0xd,0x0b7eee
0b7e7e  jnb 0xfd3e.0xe,0x0b7e8c
0b7e82  movb RL4,0xf54a
0b7e86  andb RL4,#0x1
0b7e88  cmpb RL4,#0x0
0b7e8a  jmpr cc_NE,0x0b7e90
0b7e8c  LAB_0b7e8c: jnb r9.0x0,0x0b7eee
0b7e90  LAB_0b7e90: mov r8,#0x10
0b7e94  mov r4,0xf85e
0b7e98  and r4,#0x100
0b7e9c  cmp r4,#0x0
0b7e9e  jmpr cc_EQ,0x0b7f04
0b7ea0  mov r4,0xf858
0b7ea4  and r4,#0x100
0b7ea8  cmp r4,#0x0
0b7eaa  jmpr cc_EQ,0x0b7eba
0b7eac  mov r8,#0x11
0b7eb0  mov r4,#0xfeff
0b7eb4  and 0xf858,r4
0b7eb8  jmpr cc_UC,0x0b7f04
0b7eba  LAB_0b7eba: mov r4,0xf85a
0b7ebe  and r4,#0x100
0b7ec2  cmp r4,#0x0
0b7ec4  jmpr cc_EQ,0x0b7ed4
0b7ec6  mov r8,#0x12
0b7eca  mov r4,#0xfeff
0b7ece  and 0xf85a,r4
0b7ed2  jmpr cc_UC,0x0b7f04
0b7ed4  LAB_0b7ed4: mov r4,0xf85c
0b7ed8  and r4,#0x100
0b7edc  cmp r4,#0x0
0b7ede  jmpr cc_EQ,0x0b7f04
0b7ee0  mov r8,#0x14
0b7ee4  mov r4,#0xfeff
0b7ee8  and 0xf85c,r4
0b7eec  jmpr cc_UC,0x0b7f04
0b7eee  LAB_0b7eee: mov r4,#0xfeff
0b7ef2  and 0xf858,r4
0b7ef6  and 0xf85a,r4
0b7efa  and 0xf85c,r4
0b7efe  mov r8,#0x0
0b7f00  jmpr cc_UC,0x0b7f04
0b7f02  LAB_0b7f02: mov r8,#0x0
0b7f04  LAB_0b7f04: mov r7,#0x63
0b7f08  mov r4,#0x10
0b7f0c  and r4,r8
0b7f0e  shr r4,#0x4
0b7f10  mov r5,0x66fa
0b7f14  and r4,#0x1
0b7f16  shl r4,#0x4
0b7f18  mov r2,[r5]
0b7f1a  and r2,#0xffef
0b7f1e  or r2,r4
0b7f20  shr r4,#0x4
0b7f22  mov [r5],r2
0b7f24  cmp r4,#0x0
0b7f26  jmpr cc_EQ,0x0b7f64
0b7f28  jmpr cc_UC,0x0b7f2a
0b7f2a  LAB_0b7f2a: mov r4,0x66fa
0b7f2e  mov r5,[r4]
0b7f30  jnb r5.0x9,0x0b7f44
0b7f34  jmpr cc_UC,0x0b7f36
0b7f36  LAB_0b7f36: mov r4,#0xf
0b7f38  and r4,r8
0b7f3a  cmp r4,#0x0
0b7f3c  jmpr cc_NE,0x0b7f44
0b7f3e  jmpr cc_UC,0x0b7f40
0b7f40  LAB_0b7f40: movb RL4,#0x0
0b7f42  jmpr cc_UC,0x0b7f60
0b7f44  LAB_0b7f44: mov r4,#0x1
0b7f46  mov [-r0],r4
0b7f48  mov r12,r7
0b7f4a  mov r13,r8
0b7f4c  movbz r14,0x1728
0b7f50  movbz r15,0x177e
0b7f54  calls 0x0ae28c
0b7f58  add r0,#0x2
0b7f5a  movb RL4,#0x0
0b7f5c  bmov r4.0x0,0xff10.0x6
0b7f60  LAB_0b7f60: movbs r4,RL4
0b7f62  jmpr cc_UC,0x0b7f70
0b7f64  LAB_0b7f64: mov r4,0x66fa
0b7f68  mov r5,[r4]
0b7f6a  shr r5,#0x8
0b7f6c  and r5,#0x1
0b7f6e  mov r4,r5
0b7f70  LAB_0b7f70: cmp r4,#0x0
0b7f72  bmovn 0xff10.0x6,0xff10.0x3
0b7f76  bmov 0xfd3e.0x8,0xff10.0x6
0b7f7a  mov r4,0x66fa
0b7f7e  mov r5,[r4]
0b7f80  and r5,#0xf
0b7f84  movb 0xe193,RL5
0b7f88  mov r5,0xca98
0b7f8c  shr r5,#0x7
0b7f8e  and r5,#0x1
0b7f90  cmp r5,#0x0
0b7f92  bmovn 0xff10.0x6,0xff10.0x3
0b7f96  bmov r9.0x0,0xff10.0x6
0b7f9a  mov r5,0xf860
0b7f9e  and r5,#0x1000
0b7fa2  cmp r5,#0x0
0b7fa4  jmpr cc_NE,0x0b802e
0b7fa6  jnb 0xfd3e.0xd,0x0b801a
0b7faa  jnb 0xfd3e.0xe,0x0b7fb8
0b7fae  movb RL4,0xf54a
0b7fb2  andb RL4,#0x2
0b7fb4  cmpb RL4,#0x0
0b7fb6  jmpr cc_NE,0x0b7fbc
0b7fb8  LAB_0b7fb8: jnb r9.0x0,0x0b801a
0b7fbc  LAB_0b7fbc: mov r8,#0x10
0b7fc0  mov r4,0xf85e
0b7fc4  and r4,#0x1000
0b7fc8  cmp r4,#0x0
0b7fca  jmpr cc_EQ,0x0b8030
0b7fcc  mov r4,0xf858
0b7fd0  and r4,#0x1000
0b7fd4  cmp r4,#0x0
0b7fd6  jmpr cc_EQ,0x0b7fe6
0b7fd8  mov r8,#0x11
0b7fdc  mov r4,#0xefff
0b7fe0  and 0xf858,r4
0b7fe4  jmpr cc_UC,0x0b8030
0b7fe6  LAB_0b7fe6: mov r4,0xf85a
0b7fea  and r4,#0x1000
0b7fee  cmp r4,#0x0
0b7ff0  jmpr cc_EQ,0x0b8000
0b7ff2  mov r8,#0x12
0b7ff6  mov r4,#0xefff
0b7ffa  and 0xf85a,r4
0b7ffe  jmpr cc_UC,0x0b8030
0b8000  LAB_0b8000: mov r4,0xf85c
0b8004  and r4,#0x1000
0b8008  cmp r4,#0x0
0b800a  jmpr cc_EQ,0x0b8030
0b800c  mov r8,#0x14
0b8010  mov r4,#0xefff
0b8014  and 0xf85c,r4
0b8018  jmpr cc_UC,0x0b8030
0b801a  LAB_0b801a: mov r4,#0xefff
0b801e  and 0xf858,r4
0b8022  and 0xf85a,r4
0b8026  and 0xf85c,r4
0b802a  mov r8,#0x0
0b802c  jmpr cc_UC,0x0b8030
0b802e  LAB_0b802e: mov r8,#0x0
0b8030  LAB_0b8030: mov r7,#0x64
0b8034  mov r4,#0x10
0b8038  and r4,r8
0b803a  shr r4,#0x4
0b803c  mov r5,0x6704
0b8040  and r4,#0x1
0b8042  shl r4,#0x4
0b8044  mov r2,[r5]
0b8046  and r2,#0xffef
0b804a  or r2,r4
0b804c  shr r4,#0x4
0b804e  mov [r5],r2
0b8050  cmp r4,#0x0
0b8052  jmpr cc_EQ,0x0b8090
0b8054  jmpr cc_UC,0x0b8056
0b8056  LAB_0b8056: mov r4,0x6704
0b805a  mov r5,[r4]
0b805c  jnb r5.0x9,0x0b8070
0b8060  jmpr cc_UC,0x0b8062
0b8062  LAB_0b8062: mov r4,#0xf
0b8064  and r4,r8
0b8066  cmp r4,#0x0
0b8068  jmpr cc_NE,0x0b8070
0b806a  jmpr cc_UC,0x0b806c
0b806c  LAB_0b806c: movb RL4,#0x0
0b806e  jmpr cc_UC,0x0b808c
0b8070  LAB_0b8070: mov r4,#0x1
0b8072  mov [-r0],r4
0b8074  mov r12,r7
0b8076  mov r13,r8
0b8078  movbz r14,0x1728
0b807c  movbz r15,0x177e
0b8080  calls 0x0ae28c
0b8084  add r0,#0x2
0b8086  movb RL4,#0x0
0b8088  bmov r4.0x0,0xff10.0x6
0b808c  LAB_0b808c: movbs r4,RL4
0b808e  jmpr cc_UC,0x0b809c
0b8090  LAB_0b8090: mov r4,0x6704
0b8094  mov r5,[r4]
0b8096  shr r5,#0x8
0b8098  and r5,#0x1
0b809a  mov r4,r5
0b809c  LAB_0b809c: cmp r4,#0x0
0b809e  bmovn 0xff10.0x6,0xff10.0x3
0b80a2  bmov 0xfd3e.0x9,0xff10.0x6
0b80a6  mov r4,0x6704
0b80aa  mov r5,[r4]
0b80ac  and r5,#0xf
0b80b0  movb 0xe194,RL5
0b80b4  mov r5,0xca9a
0b80b8  shr r5,#0x7
0b80ba  and r5,#0x1
0b80bc  cmp r5,#0x0
0b80be  bmovn 0xff10.0x6,0xff10.0x3
0b80c2  bmov r9.0x0,0xff10.0x6
0b80c6  mov r5,0xf860
0b80ca  and r5,#0x4000
0b80ce  cmp r5,#0x0
0b80d0  jmpr cc_NE,0x0b815a
0b80d2  jnb 0xfd3e.0xd,0x0b8146
0b80d6  jnb 0xfd3e.0xe,0x0b80e4
0b80da  movb RL4,0xf54a
0b80de  andb RL4,#0x4
0b80e0  cmpb RL4,#0x0
0b80e2  jmpr cc_NE,0x0b80e8
0b80e4  LAB_0b80e4: jnb r9.0x0,0x0b8146
0b80e8  LAB_0b80e8: mov r8,#0x10
0b80ec  mov r4,0xf85e
0b80f0  and r4,#0x4000
0b80f4  cmp r4,#0x0
0b80f6  jmpr cc_EQ,0x0b815c
0b80f8  mov r4,0xf858
0b80fc  and r4,#0x4000
0b8100  cmp r4,#0x0
0b8102  jmpr cc_EQ,0x0b8112
0b8104  mov r8,#0x11
0b8108  mov r4,#0xbfff
0b810c  and 0xf858,r4
0b8110  jmpr cc_UC,0x0b815c
0b8112  LAB_0b8112: mov r4,0xf85a
0b8116  and r4,#0x4000
0b811a  cmp r4,#0x0
0b811c  jmpr cc_EQ,0x0b812c
0b811e  mov r8,#0x12
0b8122  mov r4,#0xbfff
0b8126  and 0xf85a,r4
0b812a  jmpr cc_UC,0x0b815c
0b812c  LAB_0b812c: mov r4,0xf85c
0b8130  and r4,#0x4000
0b8134  cmp r4,#0x0
0b8136  jmpr cc_EQ,0x0b815c
0b8138  mov r8,#0x14
0b813c  mov r4,#0xbfff
0b8140  and 0xf85c,r4
0b8144  jmpr cc_UC,0x0b815c
0b8146  LAB_0b8146: mov r4,#0xbfff
0b814a  and 0xf858,r4
0b814e  and 0xf85a,r4
0b8152  and 0xf85c,r4
0b8156  mov r8,#0x0
0b8158  jmpr cc_UC,0x0b815c
0b815a  LAB_0b815a: mov r8,#0x0
0b815c  LAB_0b815c: mov r7,#0x65
0b8160  mov r4,#0x10
0b8164  and r4,r8
0b8166  shr r4,#0x4
0b8168  mov r5,0x670e
0b816c  and r4,#0x1
0b816e  shl r4,#0x4
0b8170  mov r2,[r5]
0b8172  and r2,#0xffef
0b8176  or r2,r4
0b8178  shr r4,#0x4
0b817a  mov [r5],r2
0b817c  cmp r4,#0x0
0b817e  jmpr cc_EQ,0x0b81bc
0b8180  jmpr cc_UC,0x0b8182
0b8182  LAB_0b8182: mov r4,0x670e
0b8186  mov r5,[r4]
0b8188  jnb r5.0x9,0x0b819c
0b818c  jmpr cc_UC,0x0b818e
0b818e  LAB_0b818e: mov r4,#0xf
0b8190  and r4,r8
0b8192  cmp r4,#0x0
0b8194  jmpr cc_NE,0x0b819c
0b8196  jmpr cc_UC,0x0b8198
0b8198  LAB_0b8198: movb RL4,#0x0
0b819a  jmpr cc_UC,0x0b81b8
0b819c  LAB_0b819c: mov r4,#0x1
0b819e  mov [-r0],r4
0b81a0  mov r12,r7
0b81a2  mov r13,r8
0b81a4  movbz r14,0x1728
0b81a8  movbz r15,0x177e
0b81ac  calls 0x0ae28c
0b81b0  add r0,#0x2
0b81b2  movb RL4,#0x0
0b81b4  bmov r4.0x0,0xff10.0x6
0b81b8  LAB_0b81b8: movbs r4,RL4
0b81ba  jmpr cc_UC,0x0b81c8
0b81bc  LAB_0b81bc: mov r4,0x670e
0b81c0  mov r5,[r4]
0b81c2  shr r5,#0x8
0b81c4  and r5,#0x1
0b81c6  mov r4,r5
0b81c8  LAB_0b81c8: cmp r4,#0x0
0b81ca  bmovn 0xff10.0x6,0xff10.0x3
0b81ce  bmov 0xfd3e.0xa,0xff10.0x6
0b81d2  mov r4,0x670e
0b81d6  mov r5,[r4]
0b81d8  and r5,#0xf
0b81dc  movb 0xe195,RL5
0b81e0  jb 0xfd3e.0x8,0x0b81f2
0b81e4  jmpr cc_UC,0x0b81e6
0b81e6  LAB_0b81e6: jb 0xfd3e.0x9,0x0b81f2
0b81ea  jmpr cc_UC,0x0b81ec
0b81ec  LAB_0b81ec: jb 0xfd3e.0xa,0x0b81f2
0b81f0  jmpr cc_UC,0x0b81f6
0b81f2  LAB_0b81f2: bset 0xff10.0x6
0b81f4  jmpr cc_UC,0x0b81f8
0b81f6  LAB_0b81f6: bclr 0xff10.0x6
0b81f8  LAB_0b81f8: bmov 0xfd3e.0xc,0xff10.0x6
0b81fc  mov r4,0xca9c
0b8200  shr r4,#0x7
0b8202  and r4,#0x1
0b8204  cmp r4,#0x0
0b8206  bmovn 0xff10.0x6,0xff10.0x3
0b820a  bmov r9.0x0,0xff10.0x6
0b820e  mov r4,0xf860
0b8212  and r4,#0x400
0b8216  cmp r4,#0x0
0b8218  jmpr cc_NE,0x0b82a4
0b821a  jnb 0xfd3e.0xd,0x0b8290
0b821e  jnb 0xfd3e.0xe,0x0b822e
0b8222  movb RL4,0xf54a
0b8226  andb RL4,#0x8
0b822a  cmpb RL4,#0x0
0b822c  jmpr cc_NE,0x0b8232
0b822e  LAB_0b822e: jnb r9.0x0,0x0b8290
0b8232  LAB_0b8232: mov r8,#0x10
0b8236  mov r4,0xf85e
0b823a  and r4,#0x400
0b823e  cmp r4,#0x0
0b8240  jmpr cc_EQ,0x0b82a6
0b8242  mov r4,0xf858
0b8246  and r4,#0x400
0b824a  cmp r4,#0x0
0b824c  jmpr cc_EQ,0x0b825c
0b824e  mov r8,#0x11
0b8252  mov r4,#0xfbff
0b8256  and 0xf858,r4
0b825a  jmpr cc_UC,0x0b82a6
0b825c  LAB_0b825c: mov r4,0xf85a
0b8260  and r4,#0x400
0b8264  cmp r4,#0x0
0b8266  jmpr cc_EQ,0x0b8276
0b8268  mov r8,#0x12
0b826c  mov r4,#0xfbff
0b8270  and 0xf85a,r4
0b8274  jmpr cc_UC,0x0b82a6
0b8276  LAB_0b8276: mov r4,0xf85c
0b827a  and r4,#0x400
0b827e  cmp r4,#0x0
0b8280  jmpr cc_EQ,0x0b82a6
0b8282  mov r8,#0x14
0b8286  mov r4,#0xfbff
0b828a  and 0xf85c,r4
0b828e  jmpr cc_UC,0x0b82a6
0b8290  LAB_0b8290: mov r4,#0xfbff
0b8294  and 0xf858,r4
0b8298  and 0xf85a,r4
0b829c  and 0xf85c,r4
0b82a0  mov r8,#0x0
0b82a2  jmpr cc_UC,0x0b82a6
0b82a4  LAB_0b82a4: mov r8,#0x0
0b82a6  LAB_0b82a6: mov r7,#0x66
0b82aa  mov r4,#0x10
0b82ae  and r4,r8
0b82b0  shr r4,#0x4
0b82b2  mov r5,0x6718
0b82b6  and r4,#0x1
0b82b8  shl r4,#0x4
0b82ba  mov r2,[r5]
0b82bc  and r2,#0xffef
0b82c0  or r2,r4
0b82c2  shr r4,#0x4
0b82c4  mov [r5],r2
0b82c6  cmp r4,#0x0
0b82c8  jmpr cc_EQ,0x0b8306
0b82ca  jmpr cc_UC,0x0b82cc
0b82cc  LAB_0b82cc: mov r4,0x6718
0b82d0  mov r5,[r4]
0b82d2  jnb r5.0x9,0x0b82e6
0b82d6  jmpr cc_UC,0x0b82d8
0b82d8  LAB_0b82d8: mov r4,#0xf
0b82da  and r4,r8
0b82dc  cmp r4,#0x0
0b82de  jmpr cc_NE,0x0b82e6
0b82e0  jmpr cc_UC,0x0b82e2
0b82e2  LAB_0b82e2: movb RL4,#0x0
0b82e4  jmpr cc_UC,0x0b8302
0b82e6  LAB_0b82e6: mov r4,#0x1
0b82e8  mov [-r0],r4
0b82ea  mov r12,r7
0b82ec  mov r13,r8
0b82ee  movbz r14,0x1728
0b82f2  movbz r15,0x177e
0b82f6  calls 0x0ae28c
0b82fa  add r0,#0x2
0b82fc  movb RL4,#0x0
0b82fe  bmov r4.0x0,0xff10.0x6
0b8302  LAB_0b8302: movbs r4,RL4
0b8304  jmpr cc_UC,0x0b8312
0b8306  LAB_0b8306: mov r4,0x6718
0b830a  mov r5,[r4]
0b830c  shr r5,#0x8
0b830e  and r5,#0x1
0b8310  mov r4,r5
0b8312  LAB_0b8312: cmp r4,#0x0
0b8314  bmovn 0xff10.0x6,0xff10.0x3
0b8318  bmov 0xfd3e.0xb,0xff10.0x6
0b831c  mov r4,0x6718
0b8320  mov r5,[r4]
0b8322  and r5,#0xf
0b8326  movb 0xe196,RL5
0b832a  jb 0xfd3e.0xc,0x0b8336
0b832e  jmpr cc_UC,0x0b8330
0b8330  LAB_0b8330: jb 0xfd3e.0xb,0x0b8336
0b8334  jmpr cc_UC,0x0b833a
0b8336  LAB_0b8336: bset 0xff10.0x6
0b8338  jmpr cc_UC,0x0b833c
0b833a  LAB_0b833a: bclr 0xff10.0x6
0b833c  LAB_0b833c: bmov 0xfd3e.0xc,0xff10.0x6
0b8340  mov r7,[r0+]
0b8342  mov r8,[r0+]
0b8344  mov r9,[r0+]
0b8346  rets
*/
