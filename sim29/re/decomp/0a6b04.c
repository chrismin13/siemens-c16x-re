// can_nm_rx_timeout_cb @ 0a6b04  (794 bytes)

/* WARNING: Removing unreachable block (ram,0x0a6cac) */
/* WARNING: Removing unreachable block (ram,0x0a6c96) */
/* CAN1 NM timeout callback (from can_nm_sm 0e5ac2): debounces node-loss DTCs for api[0] 0x190 IPC
   (DTC 0x0C, 0xFDF4.10), api[4] 0x4B0 ABS (DTC 0x10, 0xFDF4.9), api[7] 0x220 TCM (DTC 0x0A,
   0xFDF4.11), api[14] 0x201 (DTC 0x0E); resets defaults */

ushort can_nm_rx_timeout_cb(ushort param_1)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  ushort uVar6;
  byte bVar7;
  
  cVar5 = (char)param_1;
  if (cVar5 == '\0') {
    uVar6 = v_can_cat_flags_fd24;
    if ((uVar6 & 8) == 0) {
      bVar7 = 0;
    }
    else {
      bVar7 = 0x11;
    }
    sVar1 = (short)(bVar7 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_092394 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092394 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
    if ((sVar1 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_092394 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((bVar7 & 0xf) != 0)))) {
      obd_fault_report_deb(0xc,bVar7,DAT_0f1712,DAT_0f1768,1,param_1);
      uVar2 = PSW;
    }
    uVar2 = PSW;
    uVar6 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
    uVar2 = v_sys_cfg_flags;
    uVar3 = PSW;
    uVar6 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar6 & 0xfbff | ((uVar3 & 0x40) >> 6) << 10;
    uVar6 = v_sys_cfg_flags;
    if ((uVar6 & 0x400) == 0) {
      uVar6 = v_vid_o2_flags;
      if ((uVar6 & 0x20) == 0) {
        can_diag_275_cruise_alive();
        can_diag_275_cruise_plaus();
      }
    }
    else {
      can_rx_ipc_defaults();
      can_diag_190_alive();
      can_diag_275_cruise_alive();
    }
    uVar6 = diag_hist_ipc_loss_log();
    return uVar6;
  }
  if (cVar5 != '\x04') {
    if (cVar5 != '\a') {
      if (cVar5 != '\x0e') {
        return param_1;
      }
      uVar6 = v_can_cat_flags_fd24;
      if ((uVar6 & 8) == 0) {
        bVar7 = 0;
      }
      else {
        bVar7 = 0x11;
      }
      sVar1 = (short)(bVar7 & 0x10) >> 4;
      *(ushort *)((uint3)((ushort)PTR_DAT_0923a8 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)((ushort)PTR_DAT_0923a8 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
      if (sVar1 == 0) {
        uVar6 = *(ushort *)((uint3)((ushort)PTR_DAT_0923a8 & 0x3fff) + 0xf0000) >> 8 & 1;
      }
      else {
        if (((*(ushort *)((uint3)((ushort)PTR_DAT_0923a8 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
           ((bVar7 & 0xf) != 0)) {
          obd_fault_report_deb(0xe,bVar7,DAT_0f1714,DAT_0f176a,1,param_1);
          uVar6 = PSW;
          cVar5 = (char)((uVar6 & 0x40) >> 6);
        }
        else {
          cVar5 = '\0';
        }
        uVar6 = (ushort)cVar5;
      }
      uVar2 = PSW;
      uVar3 = PSW;
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar2 = v_sys_cfg_flags;
      uVar4 = PSW;
      uVar3 = v_sys_cfg_flags;
      v_sys_cfg_flags = uVar3 & 0xefff | ((uVar4 & 0x40) >> 6) << 0xc;
      return uVar6;
    }
    uVar6 = v_sys_cfg_flags;
    if ((uVar6 & 8) == 0) {
      uVar6 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
      uVar6 = PSW;
      if ((uVar6 & 0x40) == 0) {
        *(ushort *)((uint3)((ushort)PTR_DAT_0923bc & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)((ushort)PTR_DAT_0923bc & 0x3fff) + 0xf0000) & 0xffef | 0x10;
        if ((*(ushort *)((uint3)((ushort)PTR_DAT_0923bc & 0x3fff) + 0xf0000) & 0x200) == 0) {
          obd_fault_report_deb(0x10,0x10,1,1,1,param_1);
          uVar6 = PSW;
          cVar5 = (char)((uVar6 & 0x40) >> 6);
        }
        else {
          cVar5 = '\0';
        }
        uVar6 = (ushort)cVar5;
        uVar2 = PSW;
        uVar3 = PSW;
        uVar4 = PSW;
        PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
        uVar2 = v_sys_cfg_flags;
        uVar4 = PSW;
        uVar3 = v_sys_cfg_flags;
        v_sys_cfg_flags = uVar3 & 0xf7ff | ((uVar4 & 0x40) >> 6) << 0xb;
        goto LAB_0a6d6e;
      }
    }
    uVar6 = v_can_cat_flags_fd24;
    if (((uVar6 & 8) == 0) || (uVar6 = v_sys_cfg_flags, (uVar6 & 8) == 0)) {
      bVar7 = 0;
    }
    else {
      bVar7 = 0x11;
    }
    sVar1 = (short)(bVar7 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_0923bc & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0923bc & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
    if (sVar1 == 0) {
      uVar6 = *(ushort *)((uint3)((ushort)PTR_DAT_0923bc & 0x3fff) + 0xf0000) >> 8 & 1;
    }
    else {
      if (((*(ushort *)((uint3)((ushort)PTR_DAT_0923bc & 0x3fff) + 0xf0000) & 0x200) == 0) ||
         ((bVar7 & 0xf) != 0)) {
        obd_fault_report_deb(0x10,bVar7,DAT_0f1716,DAT_0f176c,1,param_1);
        uVar6 = PSW;
        cVar5 = (char)((uVar6 & 0x40) >> 6);
      }
      else {
        cVar5 = '\0';
      }
      uVar6 = (ushort)cVar5;
    }
    uVar2 = PSW;
    uVar3 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar2 = v_sys_cfg_flags;
    uVar4 = PSW;
    uVar3 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar3 & 0xf7ff | ((uVar4 & 0x40) >> 6) << 0xb;
LAB_0a6d6e:
    uVar3 = v_sys_cfg_flags;
    if ((uVar3 & 0x800) != 0) {
      can_rx_tcm_defaults();
      uVar6 = can_diag_220_alive();
      return uVar6;
    }
    uVar3 = v_sys_cfg_flags;
    if ((uVar3 & 8) != 0) {
      return uVar6;
    }
    uVar6 = can_diag_220_alive();
    return uVar6;
  }
  uVar6 = v_o2_vss_flags;
  if ((uVar6 & 0x8000) == 0) {
    uVar6 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    if ((uVar6 & 0x40) == 0) {
      bVar7 = 0x10;
      goto LAB_0a6bea;
    }
  }
  uVar6 = v_can_cat_flags_fd24;
  if (((uVar6 & 8) == 0) || (uVar6 = v_o2_vss_flags, (uVar6 & 0x8000) == 0)) {
    bVar7 = 0;
  }
  else {
    bVar7 = 0x11;
  }
LAB_0a6bea:
  sVar1 = (short)(bVar7 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092380 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092380 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if (sVar1 == 0) {
    uVar6 = *(ushort *)((uint3)((ushort)PTR_DAT_092380 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_092380 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((bVar7 & 0xf) != 0)) {
      obd_fault_report_deb(10,bVar7,DAT_0f1710,DAT_0f1766,1,param_1);
      uVar6 = PSW;
      cVar5 = (char)((uVar6 & 0x40) >> 6);
    }
    else {
      cVar5 = '\0';
    }
    uVar6 = (ushort)cVar5;
  }
  uVar2 = PSW;
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar2 = v_sys_cfg_flags;
  uVar4 = PSW;
  uVar3 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar3 & 0xfdff | ((uVar4 & 0x40) >> 6) << 9;
  uVar3 = v_sys_cfg_flags;
  if ((uVar3 & 0x200) != 0) {
    uVar6 = can_rx_abs_defaults();
  }
  return uVar6;
}


/* ---- disassembly ----
0a6b04  mov [-r0],r12
0a6b06  mov [-r0],r6
0a6b08  mov r4,r12
0a6b0a  cmpb RL4,#0x0
0a6b0c  jmpr cc_EQ,0x0a6b24
0a6b0e  cmpb RL4,#0x4
0a6b10  jmpr cc_EQ,0x0a6bbc
0a6b12  cmpb RL4,#0x7
0a6b14  jmpa cc_EQ,0x0a6c6e
0a6b18  cmpb RL4,#0xe
0a6b1c  jmpa cc_EQ,0x0a6d86
0a6b20  jmpa cc_UC,0x0a6e18
0a6b24  LAB_0a6b24: jnb 0xfd24.0x3,0x0a6b2e
0a6b28  movb RL6,#0x11
0a6b2c  jmpr cc_UC,0x0a6b30
0a6b2e  LAB_0a6b2e: movb RL6,#0x0
0a6b30  LAB_0a6b30: movbz r4,RL6
0a6b32  and r4,#0x10
0a6b36  ashr r4,#0x4
0a6b38  mov r5,0x6394
0a6b3c  and r4,#0x1
0a6b3e  shl r4,#0x4
0a6b40  mov r2,[r5]
0a6b42  and r2,#0xffef
0a6b46  or r2,r4
0a6b48  shr r4,#0x4
0a6b4a  mov [r5],r2
0a6b4c  cmp r4,#0x0
0a6b4e  jmpr cc_EQ,0x0a6b8e
0a6b50  jmpr cc_UC,0x0a6b52
0a6b52  LAB_0a6b52: mov r4,0x6394
0a6b56  mov r5,[r4]
0a6b58  jnb r5.0x9,0x0a6b6e
0a6b5c  jmpr cc_UC,0x0a6b5e
0a6b5e  LAB_0a6b5e: movbz r4,RL6
0a6b60  and r4,#0xf
0a6b64  cmp r4,#0x0
0a6b66  jmpr cc_NE,0x0a6b6e
0a6b68  jmpr cc_UC,0x0a6b6a
0a6b6a  LAB_0a6b6a: movb RL4,#0x0
0a6b6c  jmpr cc_UC,0x0a6b8a
0a6b6e  LAB_0a6b6e: mov r4,#0x1
0a6b70  mov [-r0],r4
0a6b72  mov r12,#0xc
0a6b74  movbz r13,RL6
0a6b76  movbz r14,0x1712
0a6b7a  movbz r15,0x1768
0a6b7e  calls 0x0ae28c
0a6b82  add r0,#0x2
0a6b84  movb RL4,#0x0
0a6b86  bmov r4.0x0,0xff10.0x6
0a6b8a  LAB_0a6b8a: movbs r4,RL4
0a6b8c  jmpr cc_UC,0x0a6b9a
0a6b8e  LAB_0a6b8e: mov r4,0x6394
0a6b92  mov r5,[r4]
0a6b94  shr r5,#0x8
0a6b96  and r5,#0x1
0a6b98  mov r4,r5
0a6b9a  LAB_0a6b9a: cmp r4,#0x0
0a6b9c  bmovn 0xff10.0x6,0xff10.0x3
0a6ba0  bmov 0xfdf4.0xa,0xff10.0x6
0a6ba4  jb 0xfdf4.0xa,0x0a6bac
0a6ba8  jmpa cc_UC,0x0a6e08
0a6bac  LAB_0a6bac: calls 0x0a61d0
0a6bb0  calls 0x0a71a4
0a6bb4  calls 0x0a73c2
0a6bb8  jmpa cc_UC,0x0a6e14
0a6bbc  LAB_0a6bbc: jb 0xfd8a.0xf,0x0a6bda
0a6bc0  mov r4,0x6380
0a6bc4  mov r5,[r4]
0a6bc6  shr r5,#0x5
0a6bc8  and r5,#0x1
0a6bca  cmp r5,#0x0
0a6bcc  bmovn 0xff10.0x6,0xff10.0x3
0a6bd0  jb 0xff10.0x6,0x0a6bda
0a6bd4  movb RL6,#0x10
0a6bd8  jmpr cc_UC,0x0a6bea
0a6bda  LAB_0a6bda: jnb 0xfd24.0x3,0x0a6be8
0a6bde  jnb 0xfd8a.0xf,0x0a6be8
0a6be2  movb RL6,#0x11
0a6be6  jmpr cc_UC,0x0a6bea
0a6be8  LAB_0a6be8: movb RL6,#0x0
0a6bea  LAB_0a6bea: movbz r4,RL6
0a6bec  and r4,#0x10
0a6bf0  ashr r4,#0x4
0a6bf2  mov r5,0x6380
0a6bf6  and r4,#0x1
0a6bf8  shl r4,#0x4
0a6bfa  mov r2,[r5]
0a6bfc  and r2,#0xffef
0a6c00  or r2,r4
0a6c02  shr r4,#0x4
0a6c04  mov [r5],r2
0a6c06  cmp r4,#0x0
0a6c08  jmpr cc_EQ,0x0a6c48
0a6c0a  jmpr cc_UC,0x0a6c0c
0a6c0c  LAB_0a6c0c: mov r4,0x6380
0a6c10  mov r5,[r4]
0a6c12  jnb r5.0x9,0x0a6c28
0a6c16  jmpr cc_UC,0x0a6c18
0a6c18  LAB_0a6c18: movbz r4,RL6
0a6c1a  and r4,#0xf
0a6c1e  cmp r4,#0x0
0a6c20  jmpr cc_NE,0x0a6c28
0a6c22  jmpr cc_UC,0x0a6c24
0a6c24  LAB_0a6c24: movb RL4,#0x0
0a6c26  jmpr cc_UC,0x0a6c44
0a6c28  LAB_0a6c28: mov r4,#0x1
0a6c2a  mov [-r0],r4
0a6c2c  mov r12,#0xa
0a6c2e  movbz r13,RL6
0a6c30  movbz r14,0x1710
0a6c34  movbz r15,0x1766
0a6c38  calls 0x0ae28c
0a6c3c  add r0,#0x2
0a6c3e  movb RL4,#0x0
0a6c40  bmov r4.0x0,0xff10.0x6
0a6c44  LAB_0a6c44: movbs r4,RL4
0a6c46  jmpr cc_UC,0x0a6c54
0a6c48  LAB_0a6c48: mov r4,0x6380
0a6c4c  mov r5,[r4]
0a6c4e  shr r5,#0x8
0a6c50  and r5,#0x1
0a6c52  mov r4,r5
0a6c54  LAB_0a6c54: cmp r4,#0x0
0a6c56  bmovn 0xff10.0x6,0xff10.0x3
0a6c5a  bmov 0xfdf4.0x9,0xff10.0x6
0a6c5e  jb 0xfdf4.0x9,0x0a6c66
0a6c62  jmpa cc_UC,0x0a6e18
0a6c66  LAB_0a6c66: calls 0x0a6596
0a6c6a  jmpa cc_UC,0x0a6e18
0a6c6e  LAB_0a6c6e: jb 0xfdf4.0x3,0x0a6ce8
0a6c72  mov r4,0x63bc
0a6c76  mov r5,[r4]
0a6c78  shr r5,#0x5
0a6c7a  and r5,#0x1
0a6c7c  cmp r5,#0x0
0a6c7e  bmovn 0xff10.0x6,0xff10.0x3
0a6c82  jb 0xff10.0x6,0x0a6ce8
0a6c86  movb RL6,#0x10
0a6c8a  mov r5,[r4]
0a6c8c  bfldl r5,#0x10,#0x10
0a6c90  mov [r4],r5
0a6c92  mov r4,#0x1
0a6c94  cmp r4,#0x0
0a6c96  jmpr cc_EQ,0x0a6cd0
0a6c98  jmpr cc_UC,0x0a6c9a
0a6c9a  LAB_0a6c9a: mov r4,0x63bc
0a6c9e  mov r5,[r4]
0a6ca0  jnb r5.0x9,0x0a6cb2
0a6ca4  jmpr cc_UC,0x0a6ca6
0a6ca6  LAB_0a6ca6: mov r4,#0x1
0a6ca8  cmp r4,#0x0
0a6caa  jmpr cc_NE,0x0a6cae
0a6cac  jmpr cc_UC,0x0a6cb2
0a6cae  LAB_0a6cae: movb RL4,#0x0
0a6cb0  jmpr cc_UC,0x0a6ccc
0a6cb2  LAB_0a6cb2: mov r4,#0x1
0a6cb4  mov [-r0],r4
0a6cb6  mov r12,#0x10
0a6cba  movbz r13,RL6
0a6cbc  mov r14,r4
0a6cbe  mov r15,r4
0a6cc0  calls 0x0ae28c
0a6cc4  add r0,#0x2
0a6cc6  movb RL4,#0x0
0a6cc8  bmov r4.0x0,0xff10.0x6
0a6ccc  LAB_0a6ccc: movbs r4,RL4
0a6cce  jmpr cc_UC,0x0a6cdc
0a6cd0  LAB_0a6cd0: mov r4,0x63bc
0a6cd4  mov r5,[r4]
0a6cd6  shr r5,#0x8
0a6cd8  and r5,#0x1
0a6cda  mov r4,r5
0a6cdc  LAB_0a6cdc: cmp r4,#0x0
0a6cde  bmovn 0xff10.0x6,0xff10.0x3
0a6ce2  bmov 0xfdf4.0xb,0xff10.0x6
0a6ce6  jmpr cc_UC,0x0a6d6e
0a6ce8  LAB_0a6ce8: jnb 0xfd24.0x3,0x0a6cf6
0a6cec  jnb 0xfdf4.0x3,0x0a6cf6
0a6cf0  movb RL6,#0x11
0a6cf4  jmpr cc_UC,0x0a6cf8
0a6cf6  LAB_0a6cf6: movb RL6,#0x0
0a6cf8  LAB_0a6cf8: movbz r4,RL6
0a6cfa  and r4,#0x10
0a6cfe  ashr r4,#0x4
0a6d00  mov r5,0x63bc
0a6d04  and r4,#0x1
0a6d06  shl r4,#0x4
0a6d08  mov r2,[r5]
0a6d0a  and r2,#0xffef
0a6d0e  or r2,r4
0a6d10  shr r4,#0x4
0a6d12  mov [r5],r2
0a6d14  cmp r4,#0x0
0a6d16  jmpr cc_EQ,0x0a6d58
0a6d18  jmpr cc_UC,0x0a6d1a
0a6d1a  LAB_0a6d1a: mov r4,0x63bc
0a6d1e  mov r5,[r4]
0a6d20  jnb r5.0x9,0x0a6d36
0a6d24  jmpr cc_UC,0x0a6d26
0a6d26  LAB_0a6d26: movbz r4,RL6
0a6d28  and r4,#0xf
0a6d2c  cmp r4,#0x0
0a6d2e  jmpr cc_NE,0x0a6d36
0a6d30  jmpr cc_UC,0x0a6d32
0a6d32  LAB_0a6d32: movb RL4,#0x0
0a6d34  jmpr cc_UC,0x0a6d54
0a6d36  LAB_0a6d36: mov r4,#0x1
0a6d38  mov [-r0],r4
0a6d3a  mov r12,#0x10
0a6d3e  movbz r13,RL6
0a6d40  movbz r14,0x1716
0a6d44  movbz r15,0x176c
0a6d48  calls 0x0ae28c
0a6d4c  add r0,#0x2
0a6d4e  movb RL4,#0x0
0a6d50  bmov r4.0x0,0xff10.0x6
0a6d54  LAB_0a6d54: movbs r4,RL4
0a6d56  jmpr cc_UC,0x0a6d64
0a6d58  LAB_0a6d58: mov r4,0x63bc
0a6d5c  mov r5,[r4]
0a6d5e  shr r5,#0x8
0a6d60  and r5,#0x1
0a6d62  mov r4,r5
0a6d64  LAB_0a6d64: cmp r4,#0x0
0a6d66  bmovn 0xff10.0x6,0xff10.0x3
0a6d6a  bmov 0xfdf4.0xb,0xff10.0x6
0a6d6e  LAB_0a6d6e: jnb 0xfdf4.0xb,0x0a6d7c
0a6d72  calls 0x0a68a6
0a6d76  calls 0x0a726e
0a6d7a  jmpr cc_UC,0x0a6e18
0a6d7c  LAB_0a6d7c: jb 0xfdf4.0x3,0x0a6e18
0a6d80  calls 0x0a726e
0a6d84  jmpr cc_UC,0x0a6e18
0a6d86  LAB_0a6d86: jnb 0xfd24.0x3,0x0a6d90
0a6d8a  movb RL6,#0x11
0a6d8e  jmpr cc_UC,0x0a6d92
0a6d90  LAB_0a6d90: movb RL6,#0x0
0a6d92  LAB_0a6d92: movbz r4,RL6
0a6d94  and r4,#0x10
0a6d98  ashr r4,#0x4
0a6d9a  mov r5,0x63a8
0a6d9e  and r4,#0x1
0a6da0  shl r4,#0x4
0a6da2  mov r2,[r5]
0a6da4  and r2,#0xffef
0a6da8  or r2,r4
0a6daa  shr r4,#0x4
0a6dac  mov [r5],r2
0a6dae  cmp r4,#0x0
0a6db0  jmpr cc_EQ,0x0a6df0
0a6db2  jmpr cc_UC,0x0a6db4
0a6db4  LAB_0a6db4: mov r4,0x63a8
0a6db8  mov r5,[r4]
0a6dba  jnb r5.0x9,0x0a6dd0
0a6dbe  jmpr cc_UC,0x0a6dc0
0a6dc0  LAB_0a6dc0: movbz r4,RL6
0a6dc2  and r4,#0xf
0a6dc6  cmp r4,#0x0
0a6dc8  jmpr cc_NE,0x0a6dd0
0a6dca  jmpr cc_UC,0x0a6dcc
0a6dcc  LAB_0a6dcc: movb RL4,#0x0
0a6dce  jmpr cc_UC,0x0a6dec
0a6dd0  LAB_0a6dd0: mov r4,#0x1
0a6dd2  mov [-r0],r4
0a6dd4  mov r12,#0xe
0a6dd6  movbz r13,RL6
0a6dd8  movbz r14,0x1714
0a6ddc  movbz r15,0x176a
0a6de0  calls 0x0ae28c
0a6de4  add r0,#0x2
0a6de6  movb RL4,#0x0
0a6de8  bmov r4.0x0,0xff10.0x6
0a6dec  LAB_0a6dec: movbs r4,RL4
0a6dee  jmpr cc_UC,0x0a6dfc
0a6df0  LAB_0a6df0: mov r4,0x63a8
0a6df4  mov r5,[r4]
0a6df6  shr r5,#0x8
0a6df8  and r5,#0x1
0a6dfa  mov r4,r5
0a6dfc  LAB_0a6dfc: cmp r4,#0x0
0a6dfe  bmovn 0xff10.0x6,0xff10.0x3
0a6e02  bmov 0xfdf4.0xc,0xff10.0x6
0a6e06  jmpr cc_UC,0x0a6e18
0a6e08  LAB_0a6e08: jb 0xfd88.0x5,0x0a6e14
0a6e0c  calls 0x0a73c2
0a6e10  calls 0x0a756e
0a6e14  LAB_0a6e14: calls 0x09f542
0a6e18  LAB_0a6e18: mov r6,[r0+]
0a6e1a  add r0,#0x2
0a6e1c  rets
*/
