// ign_coil_diag @ 0b9c22  (1178 bytes)

/* Checks every spark (task 0x0D): compares the coil feedback time 0xF6F4[cyl] with 0x78396..0x78366
   and looks at the over-current flags FD88.4-7 -> P0351-P0354 (ids 0x1E/0x20/0x21/0x1F, 5 net bad
   sparks). With 0x7049C = 1 (stock) it only stores the fault; else it switches off coil and petrol
   (0xC913/0xC918, counters 0xC90B, 0xC90F, 0xC907). Skipped below 0 °C coolant, below 9.8 V, in
   the first 16 events, during a cylinder cut and in some tester modes */

void ign_coil_diag(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  undefined1 uVar9;
  undefined2 uVar10;
  ushort uVar11;
  ushort uVar12;
  byte bVar13;
  
  bVar4 = v_seg_cyl_next2;
  uVar11 = (ushort)v_seg_cyl_next2;
  uVar1 = (&v_coil_burn_time)[v_seg_cyl_next2];
  if ((uVar1 & 0x8000) == 0) {
    uVar10 = lib_lerp_u16((&v_coil_time_f)[v_seg_cyl_next2],uVar1,(ushort)DAT_00c915 << 8);
    (&v_coil_time_f)[bVar4] = uVar10;
  }
  if ((v_eng_flags & 0x40) != 0) {
    if (DAT_00cbe0 < 0x11) {
      return;
    }
    if ((uVar1 & 0x8000) != 0) {
      return;
    }
    if ((v_eng_flags & 2) != 0) {
      return;
    }
    if ((v_eng_flags & 1) != 0) {
      return;
    }
    uVar1 = uVar11 * 2 + 0xd362;
    if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) < (ushort)DAT_00c917 * 8) ||
       ((ushort)DAT_00c916 * 8 < *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000))) {
      uVar9 = 4;
    }
    else {
      uVar9 = 0;
    }
    if (bVar4 == 0) {
      obd_fault_report_deb(0x1e,uVar9);
      DAT_00fda0 = DAT_00fda0 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
      return;
    }
    if (bVar4 == 1) {
      obd_fault_report_deb(0x20,uVar9);
      DAT_00fda2 = DAT_00fda2 & 0xfffe | (v_flt_status_tmp & 2) >> 1;
      return;
    }
    if (bVar4 == 2) {
      obd_fault_report_deb(0x21,uVar9);
      DAT_00fda2 = DAT_00fda2 & 0xfffd | v_flt_status_tmp & 2;
      return;
    }
    if (bVar4 != 3) {
      return;
    }
    obd_fault_report_deb(0x1f,uVar9);
    DAT_00fda0 = DAT_00fda0 & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
    return;
  }
  if ((((v_cyl_cut_pattern != '\0') || (v_ect < c_coil_diag_ect_min)) || ((uVar1 & 0x8000) != 0)) ||
     (((DAT_00cbe0 < 0x11 || (uVar11 = obd_fault_symptom_flags(0x1e), (uVar11 & 1) == 0)) ||
      (((v_eng_flags & 2) != 0 || ((v_eng_flags & 1) != 0)))))) {
LAB_0b9fa0:
    if ((v_crk_flags2 & 8) != 0) {
      if ((DAT_00fda0 & 0x4000) == 0) {
        v_coil_cut_mask = v_coil_cut_mask & ~(byte)(1 << (ushort)bVar4);
      }
      else {
        v_coil_fault_mask = v_coil_fault_mask | 1;
        v_coil_cut_mask = v_coil_cut_mask | 1;
      }
      if ((DAT_00fda2 & 1) == 0) {
        v_coil_cut_mask = v_coil_cut_mask & ~(byte)(1 << (ushort)bVar4);
      }
      else {
        v_coil_fault_mask = v_coil_fault_mask | 2;
        v_coil_cut_mask = v_coil_cut_mask | 2;
      }
      if ((DAT_00fda2 & 2) == 0) {
        v_coil_cut_mask = v_coil_cut_mask & ~(byte)(1 << (ushort)bVar4);
      }
      else {
        v_coil_fault_mask = v_coil_fault_mask | 4;
        v_coil_cut_mask = v_coil_cut_mask | 4;
      }
      if ((DAT_00fda0 & 0x8000) == 0) {
        v_coil_cut_mask = v_coil_cut_mask & ~(byte)(1 << (ushort)bVar4);
      }
      else {
        v_coil_fault_mask = v_coil_fault_mask | 8;
        v_coil_cut_mask = v_coil_cut_mask | 8;
      }
    }
    return;
  }
  uVar3 = (ushort)bVar4;
  uVar11 = uVar3 + 0xc907;
  if (((c_coil_fault_retry_max <= *(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000)) ||
      ((v_pwr_flags & 0x4000) == 0)) ||
     (((v_pwr_flags & 0x8000) != 0 ||
      ((((v_crk_flags2 & 8) != 0 || ((DAT_00fd2a & 2) != 0)) || ((v_cru_flags & 1) != 0))))))
  goto LAB_0b9fa0;
  uVar2 = uVar3 + 0xc90f;
  if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) != '\0') {
    if (*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) < c_coil_fault_retry_cycles) {
      *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) + '\x01';
    }
    else {
      *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
      *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) + '\x01';
      (&v_coil_fault_cnt)[uVar3] = (byte)c_coil_fault_fuel_cut_cnt;
      if (*(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000) < c_coil_fault_retry_max) {
        v_coil_fault_mask = v_coil_fault_mask & ~(byte)(1 << (ushort)bVar4);
      }
      else {
        v_coil_fault_mask = v_coil_fault_mask | (byte)(1 << (ushort)bVar4);
      }
    }
    goto LAB_0b9f70;
  }
  bVar13 = (byte)((DAT_00fd88 & 0x10) >> 4);
  bVar5 = (byte)(((DAT_00fd88 & 0x20) >> 5) << 1);
  bVar6 = (byte)(((DAT_00fd88 & 0x40) >> 6) << 2);
  bVar7 = (byte)(((DAT_00fd88 & 0x80) >> 7) << 3);
  lib_axis_idx_a_u8(0xd8b,0x1c,v_rpm32);
  lib_axis_idx_b_u8(0xd92,0x1c,v_air_charge_pred._1_1_);
  uVar12 = lib_split2d_step_u16(0x396,0x1e);
  if (((uVar1 < uVar12) || (uVar12 = lib_split2d_step_u16(0x366,0x1e), uVar12 <= uVar1)) ||
     (bVar8 = (byte)(1 << (ushort)bVar4), ((bVar13 | bVar5 | bVar6 | bVar7) & bVar8) != 0)) {
    uVar3 = uVar3 + 0xc90b;
    uVar1 = (ushort)bVar4 * 8 + 0x8f80;
    if (*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) <
        *(byte *)((uint3)(*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 3U & 0x3fff) + 0x70000)) {
      bVar6 = (byte)(1 << (ushort)bVar4);
      bVar5 = ~bVar6;
      v_coil_fault_mask = v_coil_fault_mask & bVar5;
      *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) +
           *(char *)((uint3)(*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 2U & 0x3fff) + 0x70000)
      ;
      if (c_coil_fault_no_cut == '\0') {
        if ((byte)c_coil_fault_fuel_cut_cnt < *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000)) {
          v_coil_cut_mask = v_coil_cut_mask | bVar6;
        }
      }
      else {
        v_coil_cut_mask = v_coil_cut_mask & bVar5;
      }
      goto LAB_0b9f70;
    }
    v_ign_dwell_factor = 0x8000;
    if (c_coil_fault_no_cut == '\0') {
      *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) + '\x01';
      bVar8 = (byte)(1 << (ushort)bVar4);
      v_coil_fault_mask = v_coil_fault_mask | bVar8;
      DAT_00c914 = DAT_00c914 | bVar8;
    }
    else {
      bVar8 = ~(byte)(1 << (ushort)bVar4);
      v_coil_fault_mask = v_coil_fault_mask & bVar8;
      v_coil_cut_mask = v_coil_cut_mask & bVar8;
      DAT_00c914 = DAT_00c914 & bVar8;
      *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
    }
    if (bVar4 == 0) {
      if (bVar13 == 0) {
        obd_fault_report(0x1e,4);
      }
      else {
        obd_fault_report(0x1e,1);
      }
      goto LAB_0b9f6c;
    }
    if (bVar4 == 1) {
      if (bVar5 == 0) {
        obd_fault_report(0x20,4);
      }
      else {
        obd_fault_report(0x20,1);
      }
      goto LAB_0b9f1c;
    }
    if (bVar4 == 2) {
      if (bVar6 == 0) {
        obd_fault_report(0x21,4);
      }
      else {
        obd_fault_report(0x21,1);
      }
      goto LAB_0b9f3c;
    }
    if (bVar4 != 3) goto LAB_0b9f70;
    if (bVar7 == 0) {
      obd_fault_report(0x1f,4);
    }
    else {
      obd_fault_report(0x1f,1);
    }
  }
  else {
    bVar8 = ~bVar8;
    v_coil_fault_mask = v_coil_fault_mask & bVar8;
    uVar3 = uVar3 + 0xc90b;
    if (*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) < (byte)c_coil_fault_fuel_cut_cnt) {
      v_coil_cut_mask = v_coil_cut_mask & bVar8;
    }
    if (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) != '\0') {
      *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) + -1;
      *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 0;
      *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
      goto LAB_0b9f70;
    }
    DAT_00c914 = DAT_00c914 & bVar8;
    if (bVar4 == 0) {
      obd_fault_report(0x1e,0);
LAB_0b9f6c:
      DAT_00fda0 = DAT_00fda0 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
      goto LAB_0b9f70;
    }
    if (bVar4 == 1) {
      obd_fault_report(0x20,0);
LAB_0b9f1c:
      DAT_00fda2 = DAT_00fda2 & 0xfffe | (v_flt_status_tmp & 2) >> 1;
      goto LAB_0b9f70;
    }
    if (bVar4 == 2) {
      obd_fault_report(0x21,0);
LAB_0b9f3c:
      DAT_00fda2 = DAT_00fda2 & 0xfffd | v_flt_status_tmp & 2;
      goto LAB_0b9f70;
    }
    if (bVar4 != 3) goto LAB_0b9f70;
    obd_fault_report(0x1f,0);
  }
  DAT_00fda0 = DAT_00fda0 & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
LAB_0b9f70:
  if (bVar4 == 0) {
    DAT_00fd88 = DAT_00fd88 & 0xffef;
  }
  if (bVar4 == 1) {
    DAT_00fd88 = DAT_00fd88 & 0xffdf;
  }
  if (bVar4 == 2) {
    DAT_00fd88 = DAT_00fd88 & 0xffbf;
  }
  if (bVar4 == 3) {
    DAT_00fd88 = DAT_00fd88 & 0xff7f;
  }
  DAT_00fd88 = DAT_00fd88 & 0xfff0 | v_coil_fault_mask & 1 | v_coil_fault_mask & 2 |
               v_coil_fault_mask & 4 | v_coil_fault_mask & 8;
  return;
}


/* ---- disassembly ----
0b9c22  mov [-r0],r9
0b9c24  mov [-r0],r8
0b9c26  mov [-r0],r7
0b9c28  mov [-r0],r6
0b9c2a  movb RL7,0xcade
0b9c2e  movbz r12,RL7
0b9c30  shl r12,#0x1
0b9c32  mov r8,[r12+#0xf6f4]
0b9c36  jb r8.0xf,0x0b9c52
0b9c3a  mov r9,r12
0b9c3c  mov r12,[r9+#0xd362]
0b9c40  mov r13,r8
0b9c42  movbz r14,0xc915
0b9c46  shl r14,#0x8
0b9c48  calls 0x0a438a
0b9c4c  mov [r9+#0xd362],r4
0b9c50  mov r12,r9
0b9c52  LAB_0b9c52: jnb 0xfdbe.0x6,0x0b9c5a
0b9c56  jmpa cc_UC,0x0ba01e
0b9c5a  LAB_0b9c5a: movb RL6,0xc92f
0b9c5e  jmpa cc_NE,0x0b9fa0
0b9c62  movb RL1,0xcb55
0b9c66  cmpb RL1,0x382
0b9c6a  jmpa cc_C,0x0b9fa0
0b9c6e  jnb r8.0xf,0x0b9c76
0b9c72  jmpa cc_UC,0x0b9fa0
0b9c76  LAB_0b9c76: movb RL2,0xcbe0
0b9c7a  cmpb RL2,#0x10
0b9c7e  jmpa cc_ULE,0x0b9fa0
0b9c82  mov r12,#0x1e
0b9c86  calls 0x0b74aa
0b9c8a  jb r4.0x0,0x0b9c92
0b9c8e  jmpa cc_UC,0x0b9fa0
0b9c92  LAB_0b9c92: jnb 0xfdbe.0x1,0x0b9c9a
0b9c96  jmpa cc_UC,0x0b9fa0
0b9c9a  LAB_0b9c9a: jnb 0xfdbe.0x0,0x0b9ca2
0b9c9e  jmpa cc_UC,0x0b9fa0
0b9ca2  LAB_0b9ca2: mov r13,#0xc907
0b9ca6  movbz r12,RL7
0b9ca8  add r13,r12
0b9caa  movb RL6,[r13]
0b9cac  cmpb RL6,0x1d6
0b9cb0  jmpa cc_NC,0x0b9fa0
0b9cb4  jb 0xfd8a.0xe,0x0b9cbc
0b9cb8  jmpa cc_UC,0x0b9fa0
0b9cbc  LAB_0b9cbc: jnb 0xfd8a.0xf,0x0b9cc4
0b9cc0  jmpa cc_UC,0x0b9fa0
0b9cc4  LAB_0b9cc4: jnb 0xfd8e.0x3,0x0b9ccc
0b9cc8  jmpa cc_UC,0x0b9fa0
0b9ccc  LAB_0b9ccc: jnb 0xfd2a.0x1,0x0b9cd4
0b9cd0  jmpa cc_UC,0x0b9fa0
0b9cd4  LAB_0b9cd4: jnb 0xfd3c.0x0,0x0b9cdc
0b9cd8  jmpa cc_UC,0x0b9fa0
0b9cdc  LAB_0b9cdc: mov r9,#0xc90f
0b9ce0  add r9,r12
0b9ce2  movb RL6,[r9]
0b9ce4  jmpr cc_EQ,0x0b9d30
0b9ce6  movb RL6,[r9]
0b9ce8  cmpb RL6,0x1d4
0b9cec  jmpr cc_C,0x0b9d26
0b9cee  movb RL6,#0x0
0b9cf0  movb [r9],RL6
0b9cf2  movb RL1,[r13]
0b9cf4  addb RL1,#0x1
0b9cf6  movb [r13],RL1
0b9cf8  movb RL1,0xc9
0b9cfc  movb [r12+#0xc90b],RL1
0b9d00  movb RL1,[r13]
0b9d02  cmpb RL1,0x1d6
0b9d06  jmpr cc_C,0x0b9d16
0b9d08  movbz r8,RL7
0b9d0a  mov r1,#0x1
0b9d0c  shl r1,r8
0b9d0e  orb 0xc918,RL1
0b9d12  jmpa cc_UC,0x0b9f70
0b9d16  LAB_0b9d16: movbz r8,RL7
0b9d18  mov r6,#0x1
0b9d1a  shl r6,r8
0b9d1c  cplb RL6
0b9d1e  andb 0xc918,RL6
0b9d22  jmpa cc_UC,0x0b9f70
0b9d26  LAB_0b9d26: movb RL6,[r9]
0b9d28  addb RL6,#0x1
0b9d2a  movb [r9],RL6
0b9d2c  jmpa cc_UC,0x0b9f70
0b9d30  LAB_0b9d30: mov r1,#0x0
0b9d32  bmov r1.0x0,0xfd88.0x5
0b9d36  shl r1,#0x1
0b9d38  movb RL6,#0x0
0b9d3a  bmov r6.0x0,0xfd88.0x4
0b9d3e  orb RL6,RL1
0b9d40  mov r1,#0x0
0b9d42  bmov r1.0x0,0xfd88.0x6
0b9d46  shl r1,#0x2
0b9d48  orb RL6,RL1
0b9d4a  mov r1,#0x0
0b9d4c  bmov r1.0x0,0xfd88.0x7
0b9d50  shl r1,#0x3
0b9d52  orb RL6,RL1
0b9d54  mov [-r0],r12
0b9d56  mov [-r0],r13
0b9d58  mov r12,#0xd8b
0b9d5c  mov r13,#0x1c
0b9d60  movbz r14,0xcada
0b9d64  calls 0x0a33a8
0b9d68  mov r13,[r0+]
0b9d6a  mov r12,[r0+]
0b9d6c  mov [-r0],r13
0b9d6e  mov [-r0],r12
0b9d70  mov r12,#0xd92
0b9d74  mov r13,#0x1c
0b9d78  movbz r14,0xd6df
0b9d7c  calls 0x0a33e0
0b9d80  mov r12,[r0+]
0b9d82  mov r13,[r0+]
0b9d84  mov [-r0],r13
0b9d86  mov [-r0],r12
0b9d88  mov r12,#0x396
0b9d8c  mov r13,#0x1e
0b9d90  calls 0x0a338c
0b9d94  mov r12,[r0+]
0b9d96  mov r13,[r0+]
0b9d98  cmp r4,r8
0b9d9a  jmpa cc_UGT,0x0b9e46
0b9d9e  mov [-r0],r13
0b9da0  mov [-r0],r12
0b9da2  mov r12,#0x366
0b9da6  mov r13,#0x1e
0b9daa  calls 0x0a338c
0b9dae  mov r12,[r0+]
0b9db0  mov r13,[r0+]
0b9db2  cmp r4,r8
0b9db4  jmpa cc_ULE,0x0b9e46
0b9db8  movbz r8,RL7
0b9dba  mov r1,#0x1
0b9dbc  shl r1,r8
0b9dbe  movb RL2,RL1
0b9dc0  movb RL1,RL6
0b9dc2  andb RL1,RL2
0b9dc4  jmpa cc_NE,0x0b9e46
0b9dc8  movb RL1,RL2
0b9dca  cplb RL1
0b9dcc  andb 0xc918,RL1
0b9dd0  mov r14,#0xc90b
0b9dd4  add r14,r12
0b9dd6  movb RL6,[r14]
0b9dd8  cmpb RL6,0xc9
0b9ddc  jmpr cc_NC,0x0b9de2
0b9dde  andb 0xc913,RL1
0b9de2  LAB_0b9de2: movb RL6,[r14]
0b9de4  jmpr cc_EQ,0x0b9df6
0b9de6  movb RL6,[r14]
0b9de8  subb RL6,#0x1
0b9dea  movb [r14],RL6
0b9dec  movb RL6,#0x0
0b9dee  movb [r13],RL6
0b9df0  movb [r9],RL6
0b9df2  jmpa cc_UC,0x0b9f70
0b9df6  LAB_0b9df6: andb 0xc914,RL1
0b9dfa  cmpb RL7,#0x0
0b9dfc  jmpr cc_EQ,0x0b9e38
0b9dfe  cmpb RL7,#0x1
0b9e00  jmpr cc_EQ,0x0b9e0e
0b9e02  cmpb RL7,#0x2
0b9e04  jmpr cc_EQ,0x0b9e1c
0b9e06  cmpb RL7,#0x3
0b9e08  jmpr cc_EQ,0x0b9e2a
0b9e0a  jmpa cc_UC,0x0b9f70
0b9e0e  LAB_0b9e0e: mov r12,#0x20
0b9e12  mov r13,#0x0
0b9e14  calls 0x0b6f98
0b9e18  jmpa cc_UC,0x0b9f1c
0b9e1c  LAB_0b9e1c: mov r12,#0x21
0b9e20  mov r13,#0x0
0b9e22  calls 0x0b6f98
0b9e26  jmpa cc_UC,0x0b9f3c
0b9e2a  LAB_0b9e2a: mov r12,#0x1f
0b9e2e  mov r13,#0x0
0b9e30  calls 0x0b6f98
0b9e34  jmpa cc_UC,0x0b9f5c
0b9e38  LAB_0b9e38: mov r12,#0x1e
0b9e3c  mov r13,#0x0
0b9e3e  calls 0x0b6f98
0b9e42  jmpa cc_UC,0x0b9f6c
0b9e46  LAB_0b9e46: mov r13,#0xc90b
0b9e4a  add r13,r12
0b9e4c  movb RL1,[r13]
0b9e4e  mov r12,#0x8f80
0b9e52  movbz r8,RL7
0b9e54  shl r8,#0x3
0b9e56  add r12,r8
0b9e58  mov r8,[r12]
0b9e5a  movb RL2,[r8+#0x3]
0b9e5e  cmpb RL1,RL2
0b9e60  jmpr cc_NC,0x0b9e9e
0b9e62  movbz r8,RL7
0b9e64  mov r6,#0x1
0b9e66  shl r6,r8
0b9e68  movb RL2,RL6
0b9e6a  movb RL1,RL2
0b9e6c  cplb RL1
0b9e6e  andb 0xc918,RL1
0b9e72  mov r8,[r12]
0b9e74  movb RL6,[r8+#0x2]
0b9e78  movb RL3,[r13]
0b9e7a  addb RL3,RL6
0b9e7c  movb [r13],RL3
0b9e7e  movb RL6,0x49c
0b9e82  jmpr cc_EQ,0x0b9e8c
0b9e84  andb 0xc913,RL1
0b9e88  jmpa cc_UC,0x0b9f70
0b9e8c  LAB_0b9e8c: movb RL6,[r13]
0b9e8e  cmpb RL6,0xc9
0b9e92  jmpa cc_ULE,0x0b9f70
0b9e96  orb 0xc913,RL2
0b9e9a  jmpa cc_UC,0x0b9f70
0b9e9e  LAB_0b9e9e: mov r8,#0x8000
0b9ea2  mov 0xf6ea,r8
0b9ea6  movb RL1,0x49c
0b9eaa  jmpr cc_EQ,0x0b9ec8
0b9eac  movbz r12,RL7
0b9eae  mov r2,#0x1
0b9eb0  shl r2,r12
0b9eb2  movb RL1,RL2
0b9eb4  cplb RL1
0b9eb6  andb 0xc918,RL1
0b9eba  andb 0xc913,RL1
0b9ebe  andb 0xc914,RL1
0b9ec2  movb RL1,#0x0
0b9ec4  movb [r9],RL1
0b9ec6  jmpr cc_UC,0x0b9edc
0b9ec8  LAB_0b9ec8: movb RL1,[r9]
0b9eca  addb RL1,#0x1
0b9ecc  movb [r9],RL1
0b9ece  movbz r8,RL7
0b9ed0  mov r1,#0x1
0b9ed2  shl r1,r8
0b9ed4  orb 0xc918,RL1
0b9ed8  orb 0xc914,RL1
0b9edc  LAB_0b9edc: cmpb RL7,#0x0
0b9ede  jmpr cc_EQ,0x0b9ef0
0b9ee0  cmpb RL7,#0x1
0b9ee2  jmpr cc_EQ,0x0b9f02
0b9ee4  cmpb RL7,#0x2
0b9ee6  jmpr cc_EQ,0x0b9f22
0b9ee8  cmpb RL7,#0x3
0b9eea  jmpr cc_EQ,0x0b9f42
0b9eec  jmpa cc_UC,0x0b9f70
0b9ef0  LAB_0b9ef0: jnb r6.0x0,0x0b9f62
0b9ef4  mov r12,#0x1e
0b9ef8  mov r13,#0x1
0b9efa  calls 0x0b6f98
0b9efe  jmpa cc_UC,0x0b9f6c
0b9f02  LAB_0b9f02: jnb r6.0x1,0x0b9f12
0b9f06  mov r12,#0x20
0b9f0a  mov r13,#0x1
0b9f0c  calls 0x0b6f98
0b9f10  jmpr cc_UC,0x0b9f1c
0b9f12  LAB_0b9f12: mov r12,#0x20
0b9f16  mov r13,#0x4
0b9f18  calls 0x0b6f98
0b9f1c  LAB_0b9f1c: bmov 0xfda2.0x0,0xfd9c.0x1
0b9f20  jmpr cc_UC,0x0b9f70
0b9f22  LAB_0b9f22: jnb r6.0x2,0x0b9f32
0b9f26  mov r12,#0x21
0b9f2a  mov r13,#0x1
0b9f2c  calls 0x0b6f98
0b9f30  jmpr cc_UC,0x0b9f3c
0b9f32  LAB_0b9f32: mov r12,#0x21
0b9f36  mov r13,#0x4
0b9f38  calls 0x0b6f98
0b9f3c  LAB_0b9f3c: bmov 0xfda2.0x1,0xfd9c.0x1
0b9f40  jmpr cc_UC,0x0b9f70
0b9f42  LAB_0b9f42: jnb r6.0x3,0x0b9f52
0b9f46  mov r12,#0x1f
0b9f4a  mov r13,#0x1
0b9f4c  calls 0x0b6f98
0b9f50  jmpr cc_UC,0x0b9f5c
0b9f52  LAB_0b9f52: mov r12,#0x1f
0b9f56  mov r13,#0x4
0b9f58  calls 0x0b6f98
0b9f5c  LAB_0b9f5c: bmov 0xfda0.0xf,0xfd9c.0x1
0b9f60  jmpr cc_UC,0x0b9f70
0b9f62  LAB_0b9f62: mov r12,#0x1e
0b9f66  mov r13,#0x4
0b9f68  calls 0x0b6f98
0b9f6c  LAB_0b9f6c: bmov 0xfda0.0xe,0xfd9c.0x1
0b9f70  LAB_0b9f70: cmpb RL7,#0x0
0b9f72  jmpr cc_NE,0x0b9f76
0b9f74  bclr 0xfd88.0x4
0b9f76  LAB_0b9f76: cmpb RL7,#0x1
0b9f78  jmpr cc_NE,0x0b9f7c
0b9f7a  bclr 0xfd88.0x5
0b9f7c  LAB_0b9f7c: cmpb RL7,#0x2
0b9f7e  jmpr cc_NE,0x0b9f82
0b9f80  bclr 0xfd88.0x6
0b9f82  LAB_0b9f82: cmpb RL7,#0x3
0b9f84  jmpr cc_NE,0x0b9f88
0b9f86  bclr 0xfd88.0x7
0b9f88  LAB_0b9f88: movb RL6,0xc918
0b9f8c  bmov 0xfd88.0x0,r6.0x0
0b9f90  bmov 0xfd88.0x1,r6.0x1
0b9f94  bmov 0xfd88.0x2,r6.0x2
0b9f98  bmov 0xfd88.0x3,r6.0x3
0b9f9c  jmpa cc_UC,0x0ba0b2
0b9fa0  LAB_0b9fa0: jb 0xfd8e.0x3,0x0b9fa8
0b9fa4  jmpa cc_UC,0x0ba0b2
0b9fa8  LAB_0b9fa8: jnb 0xfda0.0xe,0x0b9fb8
0b9fac  movb RL6,#0x1
0b9fae  orb 0xc918,RL6
0b9fb2  orb 0xc913,RL6
0b9fb6  jmpr cc_UC,0x0b9fc4
0b9fb8  LAB_0b9fb8: movbz r8,RL7
0b9fba  mov r6,#0x1
0b9fbc  shl r6,r8
0b9fbe  cplb RL6
0b9fc0  andb 0xc913,RL6
0b9fc4  LAB_0b9fc4: jnb 0xfda2.0x0,0x0b9fd4
0b9fc8  movb RL6,#0x2
0b9fca  orb 0xc918,RL6
0b9fce  orb 0xc913,RL6
0b9fd2  jmpr cc_UC,0x0b9fe0
0b9fd4  LAB_0b9fd4: movbz r8,RL7
0b9fd6  mov r6,#0x1
0b9fd8  shl r6,r8
0b9fda  cplb RL6
0b9fdc  andb 0xc913,RL6
0b9fe0  LAB_0b9fe0: jnb 0xfda2.0x1,0x0b9ff0
0b9fe4  movb RL6,#0x4
0b9fe6  orb 0xc918,RL6
0b9fea  orb 0xc913,RL6
0b9fee  jmpr cc_UC,0x0b9ffc
0b9ff0  LAB_0b9ff0: movbz r8,RL7
0b9ff2  mov r6,#0x1
0b9ff4  shl r6,r8
0b9ff6  cplb RL6
0b9ff8  andb 0xc913,RL6
0b9ffc  LAB_0b9ffc: jnb 0xfda0.0xf,0x0ba00e
0ba000  movb RL6,#0x8
0ba002  orb 0xc918,RL6
0ba006  orb 0xc913,RL6
0ba00a  jmpa cc_UC,0x0ba0b2
0ba00e  LAB_0ba00e: movbz r8,RL7
0ba010  mov r6,#0x1
0ba012  shl r6,r8
0ba014  cplb RL6
0ba016  andb 0xc913,RL6
0ba01a  jmpa cc_UC,0x0ba0b2
0ba01e  LAB_0ba01e: movb RL6,0xcbe0
0ba022  cmpb RL6,#0x10
0ba026  jmpa cc_ULE,0x0ba0b2
0ba02a  jb r8.0xf,0x0ba0b2
0ba02e  jb 0xfdbe.0x1,0x0ba0b2
0ba032  jb 0xfdbe.0x0,0x0ba0b2
0ba036  mov r13,#0xd362
0ba03a  add r13,r12
0ba03c  mov r8,[r13]
0ba03e  movbz r9,0xc917
0ba042  shl r9,#0x3
0ba044  cmp r8,r9
0ba046  jmpr cc_C,0x0ba054
0ba048  mov r8,[r13]
0ba04a  movbz r9,0xc916
0ba04e  shl r9,#0x3
0ba050  cmp r8,r9
0ba052  jmpr cc_ULE,0x0ba058
0ba054  LAB_0ba054: movb RL1,#0x4
0ba056  jmpr cc_UC,0x0ba05a
0ba058  LAB_0ba058: movb RL1,#0x0
0ba05a  LAB_0ba05a: cmpb RL7,#0x0
0ba05c  jmpr cc_EQ,0x0ba0a2
0ba05e  cmpb RL7,#0x1
0ba060  jmpr cc_EQ,0x0ba06c
0ba062  cmpb RL7,#0x2
0ba064  jmpr cc_EQ,0x0ba07e
0ba066  cmpb RL7,#0x3
0ba068  jmpr cc_EQ,0x0ba090
0ba06a  jmpr cc_UC,0x0ba0b2
0ba06c  LAB_0ba06c: mov r12,#0x20
0ba070  mov r8,r1
0ba072  movbz r13,RL1
0ba074  calls 0x0b6b68
0ba078  bmov 0xfda2.0x0,0xfd9c.0x1
0ba07c  jmpr cc_UC,0x0ba0b2
0ba07e  LAB_0ba07e: mov r12,#0x21
0ba082  mov r8,r1
0ba084  movbz r13,RL1
0ba086  calls 0x0b6b68
0ba08a  bmov 0xfda2.0x1,0xfd9c.0x1
0ba08e  jmpr cc_UC,0x0ba0b2
0ba090  LAB_0ba090: mov r12,#0x1f
0ba094  mov r8,r1
0ba096  movbz r13,RL1
0ba098  calls 0x0b6b68
0ba09c  bmov 0xfda0.0xf,0xfd9c.0x1
0ba0a0  jmpr cc_UC,0x0ba0b2
0ba0a2  LAB_0ba0a2: mov r12,#0x1e
0ba0a6  mov r8,r1
0ba0a8  movbz r13,RL1
0ba0aa  calls 0x0b6b68
0ba0ae  bmov 0xfda0.0xe,0xfd9c.0x1
0ba0b2  LAB_0ba0b2: mov r6,[r0+]
0ba0b4  mov r7,[r0+]
0ba0b6  mov r8,[r0+]
0ba0b8  mov r9,[r0+]
0ba0ba  rets
*/
