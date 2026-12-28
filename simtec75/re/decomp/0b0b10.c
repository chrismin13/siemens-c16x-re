// can_rx_382 @ 0b0b10  (246 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Receives CAN message 0x382 from an automatic or automated gearbox: status bits 0xFD30, gear
   0xC77F, 0xC780, 0xC781, 0xD140, and reports gearbox faults 0x50/0x51. dormant here: manual
   gearbox */

void can_rx_382(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  undefined1 uVar6;
  ushort uVar7;
  
  DAT_00d152 = DAT_00d152 | 0x200;
  if ((v_flt_active_50 & 0x10) == 0) {
    uVar1 = (ushort)(v_can_tx_buf >> 7) << 0xb;
    if (((v_can_tx_buf & 0x10) == 0) || ((v_can_flags & 0x2000) == 0)) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    uVar2 = ((PSW & 0x40) >> 6) << 4;
    if (((v_can_tx_buf & 4) == 0) || ((v_can_flags & 0x2000) == 0)) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    uVar3 = ((PSW & 0x40) >> 6) << 5;
    DAT_00c780 = DAT_00d125 & 0x3f;
    uVar4 = ((DAT_00d126 & 0x40) >> 6) << 2;
    uVar5 = ((DAT_00d126 & 0x20) >> 5) << 3;
    if (((DAT_00d126 & 8) == 0) && ((DAT_00d126 & 0x10) == 0)) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    DAT_00fd2e = DAT_00fd2e & 0xdfff | ((PSW & 0x40) >> 6) << 0xd;
    v_tcu_382_b3 = DAT_00d127;
    v_can_tcu_gear = (undefined1)((short)(DAT_00d128 & 0xf0) >> 4);
    uVar7 = DAT_00fd30 & 0xf7c3 | uVar1 | uVar2 | uVar3 | uVar4 | uVar5;
    if ((v_can_flags & 0x2000) != 0) {
      uVar7 = DAT_00fd30 & 0xf703 | uVar1 | uVar2 | uVar3 | uVar4 | uVar5 |
              ((DAT_00d128 & 4) >> 2) << 6 | ((DAT_00d128 & 2) >> 1) << 7;
    }
    DAT_00fd30 = uVar7;
    _DAT_00d140 = (ushort)DAT_00d129 * 0x100 + (ushort)DAT_00d12a;
    DAT_00fdb2 = (ushort)DAT_00d12b;
    DAT_00fd30 = DAT_00fd30 & 0xfeff | (DAT_00fdb2 & 1) << 8;
  }
  if ((v_flt_active_50 & 0x10) == 0) {
    if (((DAT_00fd30 & 0x40) == 0) || ((v_can_flags & 0x2000) == 0)) {
      obd_fault_report(0x51,0);
    }
    else {
      obd_fault_report_deb(0x51,2);
    }
    v_flt_active_50 = v_flt_active_50 & 0xfffd | v_flt_status_tmp & 2;
    if ((DAT_00fd30 & 0x80) == 0) {
      uVar6 = 0;
    }
    else {
      uVar6 = 4;
    }
    obd_fault_report_deb(0x50,uVar6);
    v_flt_active_50 = v_flt_active_50 & 0xfffe | (v_flt_status_tmp & 2) >> 1;
  }
  return;
}


/* ---- disassembly ----
0b0b10  mov r12,#0x200
0b0b14  or 0xd152,r12
0b0b18  jb 0xfda8.0x4,0x0b0bc2
0b0b1c  movbz r12,0xd124
0b0b20  mov 0xfdb2,r12
0b0b24  bmov 0xfd30.0xb,0xfdb2.0x7
0b0b28  jnb 0xfdb2.0x4,0x0b0b34
0b0b2c  jnb 0xfd36.0xd,0x0b0b34
0b0b30  bset 0xff10.0x6
0b0b32  jmpr cc_UC,0x0b0b36
0b0b34  LAB_0b0b34: bclr 0xff10.0x6
0b0b36  LAB_0b0b36: bmov 0xfd30.0x4,0xff10.0x6
0b0b3a  jnb 0xfdb2.0x2,0x0b0b46
0b0b3e  jnb 0xfd36.0xd,0x0b0b46
0b0b42  bset 0xff10.0x6
0b0b44  jmpr cc_UC,0x0b0b48
0b0b46  LAB_0b0b46: bclr 0xff10.0x6
0b0b48  LAB_0b0b48: bmov 0xfd30.0x5,0xff10.0x6
0b0b4c  movb RL1,0xd125
0b0b50  andb RL1,#0x3f
0b0b54  movb 0xc780,RL1
0b0b58  movbz r12,0xd126
0b0b5c  mov 0xfdb2,r12
0b0b60  bmov 0xfd30.0x2,0xfdb2.0x6
0b0b64  bmov 0xfd30.0x3,0xfdb2.0x5
0b0b68  jb 0xfdb2.0x3,0x0b0b72
0b0b6c  jb 0xfdb2.0x4,0x0b0b72
0b0b70  jmpr cc_UC,0x0b0b76
0b0b72  LAB_0b0b72: bset 0xff10.0x6
0b0b74  jmpr cc_UC,0x0b0b78
0b0b76  LAB_0b0b76: bclr 0xff10.0x6
0b0b78  LAB_0b0b78: bmov 0xfd2e.0xd,0xff10.0x6
0b0b7c  movb RL1,0xd127
0b0b80  movb 0xc781,RL1
0b0b84  movbz r12,0xd128
0b0b88  mov 0xfdb2,r12
0b0b8c  movb RL2,0xd128
0b0b90  and r2,#0xf0
0b0b94  ashr r2,#0x4
0b0b96  movb 0xc77f,RL2
0b0b9a  jnb 0xfd36.0xd,0x0b0ba6
0b0b9e  bmov 0xfd30.0x6,0xfdb2.0x2
0b0ba2  bmov 0xfd30.0x7,0xfdb2.0x1
0b0ba6  LAB_0b0ba6: movbz r12,0xd129
0b0baa  shl r12,#0x8
0b0bac  movbz r13,0xd12a
0b0bb0  add r12,r13
0b0bb2  mov 0xd140,r12
0b0bb6  movbz r13,0xd12b
0b0bba  mov 0xfdb2,r13
0b0bbe  bmov 0xfd30.0x8,0xfdb2.0x0
0b0bc2  LAB_0b0bc2: jb 0xfda8.0x4,0x0b0c04
0b0bc6  jnb 0xfd30.0x6,0x0b0bda
0b0bca  jnb 0xfd36.0xd,0x0b0bda
0b0bce  mov r12,#0x51
0b0bd2  mov r13,#0x2
0b0bd4  calls 0x0b6b68
0b0bd8  jmpr cc_UC,0x0b0be4
0b0bda  LAB_0b0bda: mov r12,#0x51
0b0bde  mov r13,#0x0
0b0be0  calls 0x0b6f98
0b0be4  LAB_0b0be4: bmov 0xfda8.0x1,0xfd9c.0x1
0b0be8  jnb 0xfd30.0x7,0x0b0bf0
0b0bec  movb RL1,#0x4
0b0bee  jmpr cc_UC,0x0b0bf2
0b0bf0  LAB_0b0bf0: movb RL1,#0x0
0b0bf2  LAB_0b0bf2: mov [-r0],r1
0b0bf4  mov r12,#0x50
0b0bf8  mov r1,[r0+]
0b0bfa  movbz r13,RL1
0b0bfc  calls 0x0b6b68
0b0c00  bmov 0xfda8.0x0,0xfd9c.0x1
0b0c04  LAB_0b0c04: rets
*/
