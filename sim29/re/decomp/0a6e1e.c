// can_nm_rx_ok_cb @ 0a6e1e  (734 bytes)

/* WARNING: Removing unreachable block (ram,0x0a6fb6) */
/* WARNING: Removing unreachable block (ram,0x0a70b4) */
/* WARNING: Removing unreachable block (ram,0x0a6e64) */
/* WARNING: Removing unreachable block (ram,0x0a6f32) */
/* WARNING: Removing unreachable block (ram,0x0a703c) */
/* CAN1 NM frame-OK callback (from can_nm_sm 0e5ac2): clears bus-off DTC 0x0B (0xFDF4.8) and heals
   corresponding node-timeout DTC (0x0C/0x10/0x0A/0x0E) */

ushort can_nm_rx_ok_cb(byte param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  char cVar4;
  ushort uVar5;
  byte bVar6;
  
  uVar5 = v_can_cat_flags_fd24;
  if ((uVar5 & 0x40) == 0) {
    bVar6 = 0;
  }
  else {
    bVar6 = 0x10;
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_09238a & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09238a & 0x3fff) + 0xf0000) & 0xffef |
       ((short)(ushort)bVar6 >> 4) << 4;
  if (((short)(ushort)bVar6 >> 4 != 0) &&
     ((*(ushort *)((uint3)((ushort)PTR_DAT_09238a & 0x3fff) + 0xf0000) & 0x200) == 0)) {
    obd_fault_report_deb(0xb,bVar6,DAT_0f1711,DAT_0f1767,1);
  }
  uVar5 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
  uVar2 = PSW;
  uVar5 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar5 & 0xfeff | ((uVar2 & 0x40) >> 6) << 8;
  if (param_1 == 0) {
    uVar5 = v_can_cat_flags_fd24;
    if ((uVar5 & 8) == 0) {
      bVar6 = 0;
    }
    else {
      bVar6 = 0x10;
    }
    *(ushort *)((uint3)((ushort)PTR_DAT_092394 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092394 & 0x3fff) + 0xf0000) & 0xffef |
         ((short)(ushort)bVar6 >> 4) << 4;
    if (((short)(ushort)bVar6 >> 4 != 0) &&
       ((*(ushort *)((uint3)((ushort)PTR_DAT_092394 & 0x3fff) + 0xf0000) & 0x200) == 0)) {
      obd_fault_report_deb(0xc,bVar6,DAT_0f1712,DAT_0f1768,1);
      uVar1 = PSW;
    }
    uVar1 = PSW;
    uVar5 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar1 = v_sys_cfg_flags;
    uVar2 = PSW;
    uVar5 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar5 & 0xfbff | ((uVar2 & 0x40) >> 6) << 10;
    uVar5 = diag_hist_ipc_loss_log();
    return uVar5;
  }
  if (param_1 != 4) {
    if (param_1 == 7) {
      uVar5 = v_can_cat_flags_fd24;
      if ((uVar5 & 8) == 0) {
        bVar6 = 0;
      }
      else {
        bVar6 = 0x10;
      }
      *(ushort *)((uint3)((ushort)PTR_DAT_0923bc & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)((ushort)PTR_DAT_0923bc & 0x3fff) + 0xf0000) & 0xffef |
           ((short)(ushort)bVar6 >> 4) << 4;
      if ((short)(ushort)bVar6 >> 4 == 0) {
        uVar5 = *(ushort *)((uint3)((ushort)PTR_DAT_0923bc & 0x3fff) + 0xf0000) >> 8 & 1;
      }
      else {
        if ((*(ushort *)((uint3)((ushort)PTR_DAT_0923bc & 0x3fff) + 0xf0000) & 0x200) == 0) {
          obd_fault_report_deb(0x10,bVar6,DAT_0f1716,DAT_0f176c,1);
          uVar5 = PSW;
          cVar4 = (char)((uVar5 & 0x40) >> 6);
        }
        else {
          cVar4 = '\0';
        }
        uVar5 = (ushort)cVar4;
      }
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
      uVar1 = v_sys_cfg_flags;
      uVar3 = PSW;
      uVar2 = v_sys_cfg_flags;
      v_sys_cfg_flags = uVar2 & 0xf7ff | ((uVar3 & 0x40) >> 6) << 0xb;
      return uVar5;
    }
    if (param_1 != 0xe) {
      return (ushort)param_1;
    }
    uVar5 = v_can_cat_flags_fd24;
    if ((uVar5 & 8) == 0) {
      bVar6 = 0;
    }
    else {
      bVar6 = 0x10;
    }
    *(ushort *)((uint3)((ushort)PTR_DAT_0923a8 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0923a8 & 0x3fff) + 0xf0000) & 0xffef |
         ((short)(ushort)bVar6 >> 4) << 4;
    if ((short)(ushort)bVar6 >> 4 == 0) {
      uVar5 = *(ushort *)((uint3)((ushort)PTR_DAT_0923a8 & 0x3fff) + 0xf0000) >> 8 & 1;
    }
    else {
      if ((*(ushort *)((uint3)((ushort)PTR_DAT_0923a8 & 0x3fff) + 0xf0000) & 0x200) == 0) {
        obd_fault_report_deb(0xe,bVar6,DAT_0f1714,DAT_0f176a,1);
        uVar5 = PSW;
        cVar4 = (char)((uVar5 & 0x40) >> 6);
      }
      else {
        cVar4 = '\0';
      }
      uVar5 = (ushort)cVar4;
    }
    uVar1 = PSW;
    uVar2 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar1 = v_sys_cfg_flags;
    uVar3 = PSW;
    uVar2 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar2 & 0xefff | ((uVar3 & 0x40) >> 6) << 0xc;
    return uVar5;
  }
  uVar5 = v_o2_vss_flags;
  if ((uVar5 & 0x8000) == 0) {
    uVar5 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    if ((uVar5 & 0x40) == 0) {
      bVar6 = 0x10;
      goto LAB_0a6efc;
    }
  }
  uVar5 = v_can_cat_flags_fd24;
  if (((uVar5 & 8) == 0) || (uVar5 = v_o2_vss_flags, (uVar5 & 0x8000) == 0)) {
    bVar6 = 0;
  }
  else {
    bVar6 = 0x10;
  }
LAB_0a6efc:
  *(ushort *)((uint3)((ushort)PTR_DAT_092380 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092380 & 0x3fff) + 0xf0000) & 0xffef |
       ((short)(ushort)bVar6 >> 4) << 4;
  if ((short)(ushort)bVar6 >> 4 == 0) {
    uVar5 = *(ushort *)((uint3)((ushort)PTR_DAT_092380 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if ((*(ushort *)((uint3)((ushort)PTR_DAT_092380 & 0x3fff) + 0xf0000) & 0x200) == 0) {
      obd_fault_report_deb(10,bVar6,DAT_0f1710,DAT_0f1766,1);
      uVar5 = PSW;
      cVar4 = (char)((uVar5 & 0x40) >> 6);
    }
    else {
      cVar4 = '\0';
    }
    uVar5 = (ushort)cVar4;
  }
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_sys_cfg_flags;
  uVar3 = PSW;
  uVar2 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar2 & 0xfdff | ((uVar3 & 0x40) >> 6) << 9;
  return uVar5;
}


/* ---- disassembly ----
0a6e1e  mov [-r0],r12
0a6e20  mov [-r0],r6
0a6e22  jnb 0xfd24.0x6,0x0a6e2c
0a6e26  movb RL6,#0x10
0a6e2a  jmpr cc_UC,0x0a6e2e
0a6e2c  LAB_0a6e2c: movb RL6,#0x0
0a6e2e  LAB_0a6e2e: movbz r4,RL6
0a6e30  and r4,#0x10
0a6e34  ashr r4,#0x4
0a6e36  mov r5,0x638a
0a6e3a  and r4,#0x1
0a6e3c  shl r4,#0x4
0a6e3e  mov r2,[r5]
0a6e40  and r2,#0xffef
0a6e44  or r2,r4
0a6e46  shr r4,#0x4
0a6e48  mov [r5],r2
0a6e4a  cmp r4,#0x0
0a6e4c  jmpr cc_EQ,0x0a6e8c
0a6e4e  jmpr cc_UC,0x0a6e50
0a6e50  LAB_0a6e50: mov r4,0x638a
0a6e54  mov r5,[r4]
0a6e56  jnb r5.0x9,0x0a6e6c
0a6e5a  jmpr cc_UC,0x0a6e5c
0a6e5c  LAB_0a6e5c: movbz r4,RL6
0a6e5e  and r4,#0xf
0a6e62  cmp r4,#0x0
0a6e64  jmpr cc_NE,0x0a6e6c
0a6e66  jmpr cc_UC,0x0a6e68
0a6e68  LAB_0a6e68: movb RL4,#0x0
0a6e6a  jmpr cc_UC,0x0a6e88
0a6e6c  LAB_0a6e6c: mov r4,#0x1
0a6e6e  mov [-r0],r4
0a6e70  mov r12,#0xb
0a6e72  movbz r13,RL6
0a6e74  movbz r14,0x1711
0a6e78  movbz r15,0x1767
0a6e7c  calls 0x0ae28c
0a6e80  add r0,#0x2
0a6e82  movb RL4,#0x0
0a6e84  bmov r4.0x0,0xff10.0x6
0a6e88  LAB_0a6e88: movbs r4,RL4
0a6e8a  jmpr cc_UC,0x0a6e98
0a6e8c  LAB_0a6e8c: mov r4,0x638a
0a6e90  mov r5,[r4]
0a6e92  shr r5,#0x8
0a6e94  and r5,#0x1
0a6e96  mov r4,r5
0a6e98  LAB_0a6e98: cmp r4,#0x0
0a6e9a  bmovn 0xff10.0x6,0xff10.0x3
0a6e9e  bmov 0xfdf4.0x8,0xff10.0x6
0a6ea2  movb RL4,[r0+#0x2]
0a6ea6  cmpb RL4,#0x0
0a6ea8  jmpr cc_EQ,0x0a6ebe
0a6eaa  cmpb RL4,#0x4
0a6eac  jmpr cc_EQ,0x0a6ece
0a6eae  cmpb RL4,#0x7
0a6eb0  jmpr cc_EQ,0x0a6f74
0a6eb2  cmpb RL4,#0xe
0a6eb6  jmpa cc_EQ,0x0a6ffa
0a6eba  jmpa cc_UC,0x0a70f6
0a6ebe  LAB_0a6ebe: jb 0xfd24.0x3,0x0a6ec6
0a6ec2  jmpa cc_UC,0x0a707c
0a6ec6  LAB_0a6ec6: movb RL6,#0x10
0a6eca  jmpa cc_UC,0x0a707e
0a6ece  LAB_0a6ece: jb 0xfd8a.0xf,0x0a6eec
0a6ed2  mov r4,0x6380
0a6ed6  mov r5,[r4]
0a6ed8  shr r5,#0x5
0a6eda  and r5,#0x1
0a6edc  cmp r5,#0x0
0a6ede  bmovn 0xff10.0x6,0xff10.0x3
0a6ee2  jb 0xff10.0x6,0x0a6eec
0a6ee6  movb RL6,#0x10
0a6eea  jmpr cc_UC,0x0a6efc
0a6eec  LAB_0a6eec: jnb 0xfd24.0x3,0x0a6efa
0a6ef0  jnb 0xfd8a.0xf,0x0a6efa
0a6ef4  movb RL6,#0x10
0a6ef8  jmpr cc_UC,0x0a6efc
0a6efa  LAB_0a6efa: movb RL6,#0x0
0a6efc  LAB_0a6efc: movbz r4,RL6
0a6efe  and r4,#0x10
0a6f02  ashr r4,#0x4
0a6f04  mov r5,0x6380
0a6f08  and r4,#0x1
0a6f0a  shl r4,#0x4
0a6f0c  mov r2,[r5]
0a6f0e  and r2,#0xffef
0a6f12  or r2,r4
0a6f14  shr r4,#0x4
0a6f16  mov [r5],r2
0a6f18  cmp r4,#0x0
0a6f1a  jmpr cc_EQ,0x0a6f5a
0a6f1c  jmpr cc_UC,0x0a6f1e
0a6f1e  LAB_0a6f1e: mov r4,0x6380
0a6f22  mov r5,[r4]
0a6f24  jnb r5.0x9,0x0a6f3a
0a6f28  jmpr cc_UC,0x0a6f2a
0a6f2a  LAB_0a6f2a: movbz r4,RL6
0a6f2c  and r4,#0xf
0a6f30  cmp r4,#0x0
0a6f32  jmpr cc_NE,0x0a6f3a
0a6f34  jmpr cc_UC,0x0a6f36
0a6f36  LAB_0a6f36: movb RL4,#0x0
0a6f38  jmpr cc_UC,0x0a6f56
0a6f3a  LAB_0a6f3a: mov r4,#0x1
0a6f3c  mov [-r0],r4
0a6f3e  mov r12,#0xa
0a6f40  movbz r13,RL6
0a6f42  movbz r14,0x1710
0a6f46  movbz r15,0x1766
0a6f4a  calls 0x0ae28c
0a6f4e  add r0,#0x2
0a6f50  movb RL4,#0x0
0a6f52  bmov r4.0x0,0xff10.0x6
0a6f56  LAB_0a6f56: movbs r4,RL4
0a6f58  jmpr cc_UC,0x0a6f66
0a6f5a  LAB_0a6f5a: mov r4,0x6380
0a6f5e  mov r5,[r4]
0a6f60  shr r5,#0x8
0a6f62  and r5,#0x1
0a6f64  mov r4,r5
0a6f66  LAB_0a6f66: cmp r4,#0x0
0a6f68  bmovn 0xff10.0x6,0xff10.0x3
0a6f6c  bmov 0xfdf4.0x9,0xff10.0x6
0a6f70  jmpa cc_UC,0x0a70f6
0a6f74  LAB_0a6f74: jnb 0xfd24.0x3,0x0a6f7e
0a6f78  movb RL6,#0x10
0a6f7c  jmpr cc_UC,0x0a6f80
0a6f7e  LAB_0a6f7e: movb RL6,#0x0
0a6f80  LAB_0a6f80: movbz r4,RL6
0a6f82  and r4,#0x10
0a6f86  ashr r4,#0x4
0a6f88  mov r5,0x63bc
0a6f8c  and r4,#0x1
0a6f8e  shl r4,#0x4
0a6f90  mov r2,[r5]
0a6f92  and r2,#0xffef
0a6f96  or r2,r4
0a6f98  shr r4,#0x4
0a6f9a  mov [r5],r2
0a6f9c  cmp r4,#0x0
0a6f9e  jmpr cc_EQ,0x0a6fe0
0a6fa0  jmpr cc_UC,0x0a6fa2
0a6fa2  LAB_0a6fa2: mov r4,0x63bc
0a6fa6  mov r5,[r4]
0a6fa8  jnb r5.0x9,0x0a6fbe
0a6fac  jmpr cc_UC,0x0a6fae
0a6fae  LAB_0a6fae: movbz r4,RL6
0a6fb0  and r4,#0xf
0a6fb4  cmp r4,#0x0
0a6fb6  jmpr cc_NE,0x0a6fbe
0a6fb8  jmpr cc_UC,0x0a6fba
0a6fba  LAB_0a6fba: movb RL4,#0x0
0a6fbc  jmpr cc_UC,0x0a6fdc
0a6fbe  LAB_0a6fbe: mov r4,#0x1
0a6fc0  mov [-r0],r4
0a6fc2  mov r12,#0x10
0a6fc6  movbz r13,RL6
0a6fc8  movbz r14,0x1716
0a6fcc  movbz r15,0x176c
0a6fd0  calls 0x0ae28c
0a6fd4  add r0,#0x2
0a6fd6  movb RL4,#0x0
0a6fd8  bmov r4.0x0,0xff10.0x6
0a6fdc  LAB_0a6fdc: movbs r4,RL4
0a6fde  jmpr cc_UC,0x0a6fec
0a6fe0  LAB_0a6fe0: mov r4,0x63bc
0a6fe4  mov r5,[r4]
0a6fe6  shr r5,#0x8
0a6fe8  and r5,#0x1
0a6fea  mov r4,r5
0a6fec  LAB_0a6fec: cmp r4,#0x0
0a6fee  bmovn 0xff10.0x6,0xff10.0x3
0a6ff2  bmov 0xfdf4.0xb,0xff10.0x6
0a6ff6  jmpa cc_UC,0x0a70f6
0a6ffa  LAB_0a6ffa: jnb 0xfd24.0x3,0x0a7004
0a6ffe  movb RL6,#0x10
0a7002  jmpr cc_UC,0x0a7006
0a7004  LAB_0a7004: movb RL6,#0x0
0a7006  LAB_0a7006: movbz r4,RL6
0a7008  and r4,#0x10
0a700c  ashr r4,#0x4
0a700e  mov r5,0x63a8
0a7012  and r4,#0x1
0a7014  shl r4,#0x4
0a7016  mov r2,[r5]
0a7018  and r2,#0xffef
0a701c  or r2,r4
0a701e  shr r4,#0x4
0a7020  mov [r5],r2
0a7022  cmp r4,#0x0
0a7024  jmpr cc_EQ,0x0a7064
0a7026  jmpr cc_UC,0x0a7028
0a7028  LAB_0a7028: mov r4,0x63a8
0a702c  mov r5,[r4]
0a702e  jnb r5.0x9,0x0a7044
0a7032  jmpr cc_UC,0x0a7034
0a7034  LAB_0a7034: movbz r4,RL6
0a7036  and r4,#0xf
0a703a  cmp r4,#0x0
0a703c  jmpr cc_NE,0x0a7044
0a703e  jmpr cc_UC,0x0a7040
0a7040  LAB_0a7040: movb RL4,#0x0
0a7042  jmpr cc_UC,0x0a7060
0a7044  LAB_0a7044: mov r4,#0x1
0a7046  mov [-r0],r4
0a7048  mov r12,#0xe
0a704a  movbz r13,RL6
0a704c  movbz r14,0x1714
0a7050  movbz r15,0x176a
0a7054  calls 0x0ae28c
0a7058  add r0,#0x2
0a705a  movb RL4,#0x0
0a705c  bmov r4.0x0,0xff10.0x6
0a7060  LAB_0a7060: movbs r4,RL4
0a7062  jmpr cc_UC,0x0a7070
0a7064  LAB_0a7064: mov r4,0x63a8
0a7068  mov r5,[r4]
0a706a  shr r5,#0x8
0a706c  and r5,#0x1
0a706e  mov r4,r5
0a7070  LAB_0a7070: cmp r4,#0x0
0a7072  bmovn 0xff10.0x6,0xff10.0x3
0a7076  bmov 0xfdf4.0xc,0xff10.0x6
0a707a  jmpr cc_UC,0x0a70f6
0a707c  LAB_0a707c: movb RL6,#0x0
0a707e  LAB_0a707e: movbz r4,RL6
0a7080  and r4,#0x10
0a7084  ashr r4,#0x4
0a7086  mov r5,0x6394
0a708a  and r4,#0x1
0a708c  shl r4,#0x4
0a708e  mov r2,[r5]
0a7090  and r2,#0xffef
0a7094  or r2,r4
0a7096  shr r4,#0x4
0a7098  mov [r5],r2
0a709a  cmp r4,#0x0
0a709c  jmpr cc_EQ,0x0a70dc
0a709e  jmpr cc_UC,0x0a70a0
0a70a0  LAB_0a70a0: mov r4,0x6394
0a70a4  mov r5,[r4]
0a70a6  jnb r5.0x9,0x0a70bc
0a70aa  jmpr cc_UC,0x0a70ac
0a70ac  LAB_0a70ac: movbz r4,RL6
0a70ae  and r4,#0xf
0a70b2  cmp r4,#0x0
0a70b4  jmpr cc_NE,0x0a70bc
0a70b6  jmpr cc_UC,0x0a70b8
0a70b8  LAB_0a70b8: movb RL4,#0x0
0a70ba  jmpr cc_UC,0x0a70d8
0a70bc  LAB_0a70bc: mov r4,#0x1
0a70be  mov [-r0],r4
0a70c0  mov r12,#0xc
0a70c2  movbz r13,RL6
0a70c4  movbz r14,0x1712
0a70c8  movbz r15,0x1768
0a70cc  calls 0x0ae28c
0a70d0  add r0,#0x2
0a70d2  movb RL4,#0x0
0a70d4  bmov r4.0x0,0xff10.0x6
0a70d8  LAB_0a70d8: movbs r4,RL4
0a70da  jmpr cc_UC,0x0a70e8
0a70dc  LAB_0a70dc: mov r4,0x6394
0a70e0  mov r5,[r4]
0a70e2  shr r5,#0x8
0a70e4  and r5,#0x1
0a70e6  mov r4,r5
0a70e8  LAB_0a70e8: cmp r4,#0x0
0a70ea  bmovn 0xff10.0x6,0xff10.0x3
0a70ee  bmov 0xfdf4.0xa,0xff10.0x6
0a70f2  calls 0x09f542
0a70f6  LAB_0a70f6: mov r6,[r0+]
0a70f8  add r0,#0x2
0a70fa  rets
*/
