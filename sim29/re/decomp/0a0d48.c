// cam_crk_gap_diag @ 0a0d48  (648 bytes)

/* Event 6 crank gap/sync (0de1fa) dual-cam sensor diagnostic: checks exhaust cam edge (0xFDA6.3 ->
   DTC 0x09 P0365, 0xFD20.8) & intake cam tooth window (v_cam_in_tooth 0xF567 vs 0xE06D..E -> DTC
   0x08 P0340/1, 0xFD20.7), sets 0xFDF4.7 */

void cam_crk_gap_diag(void)

{
  short sVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar7 = DAT_00fdaa;
  if (((((uVar7 & 0x1000) == 0) || (uVar7 = v_crk_sync_flags, (uVar7 & 0x200) == 0)) ||
      (uVar7 = v_mon_flags_fd2c, (uVar7 & 0x40) != 0)) ||
     (uVar7 = DAT_00fd20, (uVar7 & 0x1000) != 0)) {
    uVar6 = 0;
  }
  else {
    uVar6 = 0x10;
    uVar7 = v_cam_crk_flags;
    if ((uVar7 & 8) == 0) {
      uVar6 = 0x11;
    }
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_092376 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092376 & 0x3fff) + 0xf0000) & 0xffef | (uVar6 >> 4) << 4;
  if ((uVar6 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092376 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar6 & 0xf) != 0)))) {
    obd_fault_report_deb(9,uVar6,DAT_0f170e,DAT_0f1764,1);
  }
  uVar7 = PSW;
  uVar6 = PSW;
  PSW = uVar6 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar6 = PSW;
  uVar7 = DAT_00fd20;
  DAT_00fd20 = uVar7 & 0xfeff | ((uVar6 & 0x40) >> 6) << 8;
  uVar7 = DAT_00fdaa;
  if ((((uVar7 & 0x1000) == 0) || (uVar7 = v_crk_sync_flags, (uVar7 & 0x200) == 0)) ||
     ((uVar7 = v_mon_flags_fd2c, (uVar7 & 0x40) != 0 ||
      ((sVar1 = DAT_00f962, sVar1 != 0 || (uVar7 = DAT_00fd20, (uVar7 & 0x1000) != 0)))))) {
    uVar7 = 0;
    bVar5 = 0;
  }
  else {
    uVar7 = 0x10;
    uVar6 = v_crk_sync_flags;
    if ((uVar6 & 0x2000) == 0) {
      uVar7 = 0x12;
    }
    else {
      uVar6 = v_cam_crk_flags;
      if ((uVar6 & 4) == 0) {
        v_cam_in_tooth0 = v_cam_in_tooth;
        bVar5 = DAT_00e06f;
        bVar2 = DAT_00e071;
        sVar1 = ((ushort)bVar5 - (ushort)bVar2) - (ushort)c_cam_in_tooth_tol;
        cVar4 = (char)sVar1;
        if (sVar1 < 1) {
          DAT_00e06d = cVar4 + 'H';
        }
        else {
          DAT_00e06d = cVar4;
        }
        bVar5 = DAT_00e06f;
        cVar4 = (char)((ushort)bVar5 + (ushort)c_cam_in_tooth_tol);
        if ((ushort)bVar5 + (ushort)c_cam_in_tooth_tol < 0x49) {
          DAT_00e06e = cVar4;
        }
        else {
          DAT_00e06e = cVar4 + -0x48;
        }
      }
      else {
        v_cam_in_tooth1 = v_cam_in_tooth;
        bVar5 = DAT_00e070;
        bVar2 = DAT_00e071;
        sVar1 = ((ushort)bVar5 - (ushort)bVar2) - (ushort)c_cam_in_tooth_tol;
        cVar4 = (char)sVar1;
        if (sVar1 < 1) {
          DAT_00e06d = cVar4 + 'H';
        }
        else {
          DAT_00e06d = cVar4;
        }
        bVar5 = DAT_00e070;
        cVar4 = (char)((ushort)bVar5 + (ushort)c_cam_in_tooth_tol);
        if ((ushort)bVar5 + (ushort)c_cam_in_tooth_tol < 0x49) {
          DAT_00e06e = cVar4;
        }
        else {
          DAT_00e06e = cVar4 + -0x48;
        }
      }
      bVar5 = DAT_00e06d;
      bVar2 = DAT_00e06e;
      bVar3 = DAT_00e06e;
      if (bVar5 == bVar3 || bVar5 < bVar2) {
        if ((v_cam_in_tooth <= bVar5) || (bVar5 = DAT_00e06e, bVar5 <= v_cam_in_tooth)) {
          uVar7 = 0x11;
        }
      }
      else {
        bVar5 = DAT_00e06d;
        if ((v_cam_in_tooth <= bVar5) && (bVar5 = DAT_00e06e, bVar5 <= v_cam_in_tooth)) {
          uVar7 = 0x11;
        }
      }
    }
    cVar4 = v_cam_in_fast_deb;
    bVar5 = DAT_0f170f;
    if (cVar4 != '\0') {
      v_cam_in_fast_deb = cVar4 + -1;
      if (DAT_0f170f < 0x80) {
        bVar5 = DAT_0f170f << 1;
      }
      else {
        bVar5 = 0xff;
      }
    }
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_09236c & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09236c & 0x3fff) + 0xf0000) & 0xffef | (uVar7 >> 4) << 4;
  if ((uVar7 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_09236c & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar7 & 0xf) != 0)))) {
    obd_fault_report_deb(8,uVar7,bVar5,DAT_0f1765,1);
  }
  uVar7 = PSW;
  uVar6 = PSW;
  PSW = uVar6 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar6 = PSW;
  uVar7 = DAT_00fd20;
  DAT_00fd20 = uVar7 & 0xff7f | ((uVar6 & 0x40) >> 6) << 7;
  uVar7 = DAT_00fd20;
  if (((uVar7 & 0x80) == 0) && (uVar7 = DAT_00fd20, (uVar7 & 0x100) == 0)) {
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf;
  }
  else {
    uVar7 = PSW;
    PSW = uVar7 | 0x40;
  }
  uVar6 = PSW;
  uVar7 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar7 & 0xff7f | ((uVar6 & 0x40) >> 6) << 7;
  uVar7 = v_crk_sync_flags;
  v_crk_sync_flags = uVar7 & 0xdfff;
  uVar7 = v_cam_crk_flags;
  v_cam_crk_flags = uVar7 & 0xfff7;
  uVar7 = DAT_00fd20;
  if (((uVar7 & 0x80) != 0) && (cVar4 = v_cam_in_fast_deb, cVar4 != '\0')) {
    uVar7 = DAT_00fd20;
    DAT_00fd20 = uVar7 | 0x200;
    v_cam_in_fast_deb = 0;
  }
  return;
}


/* ---- disassembly ----
0a0d48  mov [-r0],r9
0a0d4a  mov [-r0],r8
0a0d4c  mov [-r0],r7
0a0d4e  mov [-r0],r6
0a0d50  movb RL6,#0x0
0a0d52  jnb 0xfdaa.0xc,0x0a0d70
0a0d56  jnb 0xfdd4.0x9,0x0a0d70
0a0d5a  jb 0xfd2c.0x6,0x0a0d70
0a0d5e  jb 0xfd20.0xc,0x0a0d70
0a0d62  mov r7,#0x10
0a0d66  jb 0xfda6.0x3,0x0a0d72
0a0d6a  mov r7,#0x11
0a0d6e  jmpr cc_UC,0x0a0d72
0a0d70  LAB_0a0d70: mov r7,#0x0
0a0d72  LAB_0a0d72: mov r4,#0x10
0a0d76  and r4,r7
0a0d78  shr r4,#0x4
0a0d7a  mov r5,0x6376
0a0d7e  and r4,#0x1
0a0d80  shl r4,#0x4
0a0d82  mov r2,[r5]
0a0d84  and r2,#0xffef
0a0d88  or r2,r4
0a0d8a  shr r4,#0x4
0a0d8c  mov [r5],r2
0a0d8e  cmp r4,#0x0
0a0d90  jmpr cc_EQ,0x0a0dce
0a0d92  jmpr cc_UC,0x0a0d94
0a0d94  LAB_0a0d94: mov r4,0x6376
0a0d98  mov r5,[r4]
0a0d9a  jnb r5.0x9,0x0a0dae
0a0d9e  jmpr cc_UC,0x0a0da0
0a0da0  LAB_0a0da0: mov r4,#0xf
0a0da2  and r4,r7
0a0da4  cmp r4,#0x0
0a0da6  jmpr cc_NE,0x0a0dae
0a0da8  jmpr cc_UC,0x0a0daa
0a0daa  LAB_0a0daa: movb RL4,#0x0
0a0dac  jmpr cc_UC,0x0a0dca
0a0dae  LAB_0a0dae: mov r4,#0x1
0a0db0  mov [-r0],r4
0a0db2  mov r12,#0x9
0a0db4  mov r13,r7
0a0db6  movbz r14,0x170e
0a0dba  movbz r15,0x1764
0a0dbe  calls 0x0ae28c
0a0dc2  add r0,#0x2
0a0dc4  movb RL4,#0x0
0a0dc6  bmov r4.0x0,0xff10.0x6
0a0dca  LAB_0a0dca: movbs r4,RL4
0a0dcc  jmpr cc_UC,0x0a0dda
0a0dce  LAB_0a0dce: mov r4,0x6376
0a0dd2  mov r5,[r4]
0a0dd4  shr r5,#0x8
0a0dd6  and r5,#0x1
0a0dd8  mov r4,r5
0a0dda  LAB_0a0dda: cmp r4,#0x0
0a0ddc  bmovn 0xff10.0x6,0xff10.0x3
0a0de0  bmov 0xfd20.0x8,0xff10.0x6
0a0de4  jb 0xfdaa.0xc,0x0a0dec
0a0de8  jmpa cc_UC,0x0a0f28
0a0dec  LAB_0a0dec: jb 0xfdd4.0x9,0x0a0df4
0a0df0  jmpa cc_UC,0x0a0f28
0a0df4  LAB_0a0df4: jnb 0xfd2c.0x6,0x0a0dfc
0a0df8  jmpa cc_UC,0x0a0f28
0a0dfc  LAB_0a0dfc: mov r4,0xf962
0a0e00  cmp r4,#0x0
0a0e02  jmpa cc_NE,0x0a0f28
0a0e06  jnb 0xfd20.0xc,0x0a0e0e
0a0e0a  jmpa cc_UC,0x0a0f28
0a0e0e  LAB_0a0e0e: mov r8,#0x10
0a0e12  jb 0xfdd4.0xd,0x0a0e1a
0a0e16  jmpa cc_UC,0x0a0efa
0a0e1a  LAB_0a0e1a: jnb 0xfda6.0x2,0x0a0e70
0a0e1e  movb RL4,0xf567
0a0e22  movb 0xe06c,RL4
0a0e26  movbz r9,0xe070
0a0e2a  movbz r4,0xe071
0a0e2e  sub r9,r4
0a0e30  movbz r4,0x185b
0a0e34  sub r9,r4
0a0e36  cmp r9,#0x0
0a0e38  jmpr cc_SGT,0x0a0e46
0a0e3a  mov r4,#0x48
0a0e3e  add r4,r9
0a0e40  movb 0xe06d,RL4
0a0e44  jmpr cc_UC,0x0a0e4c
0a0e46  LAB_0a0e46: mov r4,r9
0a0e48  movb 0xe06d,RL4
0a0e4c  LAB_0a0e4c: movbz r9,0xe070
0a0e50  movbz r4,0x185b
0a0e54  add r9,r4
0a0e56  cmp r9,#0x48
0a0e5a  jmpr cc_SLE,0x0a0e68
0a0e5c  mov r4,r9
0a0e5e  sub r4,#0x48
0a0e62  movb 0xe06e,RL4
0a0e66  jmpr cc_UC,0x0a0ec0
0a0e68  LAB_0a0e68: mov r4,r9
0a0e6a  movb 0xe06e,RL4
0a0e6e  jmpr cc_UC,0x0a0ec0
0a0e70  LAB_0a0e70: movb RL4,0xf567
0a0e74  movb 0xe06b,RL4
0a0e78  movbz r9,0xe06f
0a0e7c  movbz r4,0xe071
0a0e80  sub r9,r4
0a0e82  movbz r4,0x185b
0a0e86  sub r9,r4
0a0e88  cmp r9,#0x0
0a0e8a  jmpr cc_SGT,0x0a0e98
0a0e8c  mov r4,#0x48
0a0e90  add r4,r9
0a0e92  movb 0xe06d,RL4
0a0e96  jmpr cc_UC,0x0a0e9e
0a0e98  LAB_0a0e98: mov r4,r9
0a0e9a  movb 0xe06d,RL4
0a0e9e  LAB_0a0e9e: movbz r9,0xe06f
0a0ea2  movbz r4,0x185b
0a0ea6  add r9,r4
0a0ea8  cmp r9,#0x48
0a0eac  jmpr cc_SLE,0x0a0eba
0a0eae  mov r4,r9
0a0eb0  sub r4,#0x48
0a0eb4  movb 0xe06e,RL4
0a0eb8  jmpr cc_UC,0x0a0ec0
0a0eba  LAB_0a0eba: mov r4,r9
0a0ebc  movb 0xe06e,RL4
0a0ec0  LAB_0a0ec0: movb RL4,0xe06d
0a0ec4  cmpb RL4,0xe06e
0a0ec8  jmpr cc_UGT,0x0a0ee0
0a0eca  cmpb RL4,0xf567
0a0ece  jmpr cc_NC,0x0a0eda
0a0ed0  movb RL5,0xf567
0a0ed4  cmpb RL5,0xe06e
0a0ed8  jmpr cc_C,0x0a0efe
0a0eda  LAB_0a0eda: mov r8,#0x11
0a0ede  jmpr cc_UC,0x0a0efe
0a0ee0  LAB_0a0ee0: movb RL4,0xe06d
0a0ee4  cmpb RL4,0xf567
0a0ee8  jmpr cc_C,0x0a0efe
0a0eea  movb RL5,0xf567
0a0eee  cmpb RL5,0xe06e
0a0ef2  jmpr cc_C,0x0a0efe
0a0ef4  mov r8,#0x11
0a0ef8  jmpr cc_UC,0x0a0efe
0a0efa  LAB_0a0efa: mov r8,#0x12
0a0efe  LAB_0a0efe: movb RL4,0xe06a
0a0f02  cmpb RL4,#0x0
0a0f04  jmpr cc_ULE,0x0a0f22
0a0f06  subb RL4,#0x1
0a0f08  movb 0xe06a,RL4
0a0f0c  movb RL6,0x170f
0a0f10  cmpb RL6,#0x80
0a0f14  jmpr cc_NC,0x0a0f1c
0a0f16  movbz r6,RL6
0a0f18  shl r6,#0x1
0a0f1a  jmpr cc_UC,0x0a0f2a
0a0f1c  LAB_0a0f1c: movb RL6,#0xff
0a0f20  jmpr cc_UC,0x0a0f2a
0a0f22  LAB_0a0f22: movb RL6,0x170f
0a0f26  jmpr cc_UC,0x0a0f2a
0a0f28  LAB_0a0f28: mov r8,#0x0
0a0f2a  LAB_0a0f2a: mov r4,#0x10
0a0f2e  and r4,r8
0a0f30  LAB_0a0f30: shr r4,#0x4
0a0f32  mov r5,0x636c
0a0f36  and r4,#0x1
0a0f38  shl r4,#0x4
0a0f3a  mov r2,[r5]
0a0f3c  and r2,#0xffef
0a0f40  or r2,r4
0a0f42  shr r4,#0x4
0a0f44  mov [r5],r2
0a0f46  cmp r4,#0x0
0a0f48  jmpr cc_EQ,0x0a0f84
0a0f4a  jmpr cc_UC,0x0a0f4c
0a0f4c  LAB_0a0f4c: mov r4,0x636c
0a0f50  mov r5,[r4]
0a0f52  jnb r5.0x9,0x0a0f66
0a0f56  jmpr cc_UC,0x0a0f58
0a0f58  LAB_0a0f58: mov r4,#0xf
0a0f5a  and r4,r8
0a0f5c  cmp r4,#0x0
0a0f5e  jmpr cc_NE,0x0a0f66
0a0f60  jmpr cc_UC,0x0a0f62
0a0f62  LAB_0a0f62: movb RL4,#0x0
0a0f64  jmpr cc_UC,0x0a0f80
0a0f66  LAB_0a0f66: mov r4,#0x1
0a0f68  mov [-r0],r4
0a0f6a  mov r12,#0x8
0a0f6c  mov r13,r8
0a0f6e  movbz r14,RL6
0a0f70  movbz r15,0x1765
0a0f74  calls 0x0ae28c
0a0f78  add r0,#0x2
0a0f7a  movb RL4,#0x0
0a0f7c  bmov r4.0x0,0xff10.0x6
0a0f80  LAB_0a0f80: movbs r4,RL4
0a0f82  jmpr cc_UC,0x0a0f90
0a0f84  LAB_0a0f84: mov r4,0x636c
0a0f88  mov r5,[r4]
0a0f8a  shr r5,#0x8
0a0f8c  and r5,#0x1
0a0f8e  mov r4,r5
0a0f90  LAB_0a0f90: cmp r4,#0x0
0a0f92  bmovn 0xff10.0x6,0xff10.0x3
0a0f96  bmov 0xfd20.0x7,0xff10.0x6
0a0f9a  jb 0xfd20.0x7,0x0a0fa6
0a0f9e  jmpr cc_UC,0x0a0fa0
0a0fa0  LAB_0a0fa0: jb 0xfd20.0x8,0x0a0fa6
0a0fa4  jmpr cc_UC,0x0a0faa
0a0fa6  LAB_0a0fa6: bset 0xff10.0x6
0a0fa8  jmpr cc_UC,0x0a0fac
0a0faa  LAB_0a0faa: bclr 0xff10.0x6
0a0fac  LAB_0a0fac: bmov 0xfdf4.0x7,0xff10.0x6
0a0fb0  bclr 0xfdd4.0xd
0a0fb2  bclr 0xfda6.0x3
0a0fb4  jnb 0xfd20.0x7,0x0a0fc6
0a0fb8  movb RL4,0xe06a
0a0fbc  cmpb RL4,#0x0
0a0fbe  jmpr cc_ULE,0x0a0fc6
0a0fc0  bset 0xfd20.0x9
0a0fc2  movb 0xe06a,0xff1c
0a0fc6  LAB_0a0fc6: mov r6,[r0+]
0a0fc8  mov r7,[r0+]
0a0fca  mov r8,[r0+]
0a0fcc  mov r9,[r0+]
0a0fce  rets
*/
