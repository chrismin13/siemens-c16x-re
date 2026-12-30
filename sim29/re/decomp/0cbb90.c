// misf_dtc_report @ 0cbb90  (238 bytes)

/* Per-rev task 0x1B (0d279e): reports emission, catalyst-damaging, low-fuel/multi-cyl misfire DTCs
   0x79..0x7C via 0ae4fc and latches status in 0xFD56.3..6 */

void misf_dtc_report(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar5 = v_obd_dc_mil_flags;
  if ((uVar5 & 1) != 0) {
    uVar5 = v_misf_flags_a;
    if ((uVar5 & 0x4000) == 0) {
      uVar4 = 0;
    }
    else {
      uVar5 = v_thr_misf_flags;
      if ((uVar5 & 0x8000) == 0) {
        uVar4 = 0x90;
        uVar5 = v_misf_ubatt_flags;
        if ((uVar5 & 0x20) != 0) {
          uVar4 = 0xb0;
        }
      }
      else {
        uVar4 = 0x71;
      }
    }
    uVar5 = v_misf_flags_a;
    if ((uVar5 & 0x8000) == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = 0x10;
      uVar6 = v_misf_ubatt_flags;
      if ((uVar6 & 0x40) != 0) {
        uVar5 = v_misf_ubatt_flags;
        if ((uVar5 & 2) == 0) {
          uVar5 = 0x90;
        }
        else {
          uVar5 = 0x51;
        }
        uVar6 = v_misf_ubatt_flags;
        if ((uVar6 & 0x80) != 0) {
          uVar5 = uVar5 | 0x20;
        }
      }
    }
    uVar6 = v_misf_flags_b;
    if ((uVar6 & 1) == 0) {
      uVar6 = 0;
    }
    else {
      uVar6 = 0x10;
      uVar3 = v_misf_ubatt_flags;
      if ((uVar3 & 0x100) != 0) {
        uVar6 = v_misf_ubatt_flags;
        if ((uVar6 & 4) == 0) {
          uVar6 = 0x90;
        }
        else {
          uVar6 = 0x51;
        }
        uVar3 = v_misf_ubatt_flags;
        if ((uVar3 & 0x200) != 0) {
          uVar6 = uVar6 | 0x20;
        }
      }
    }
    uVar3 = v_misf_flags_a;
    if ((uVar3 & 0x4000) == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = v_thr_misf_flags;
      if (((((uVar3 & 0x8000) == 0) && (uVar3 = v_misf_ubatt_flags, (uVar3 & 2) == 0)) &&
          (uVar3 = v_misf_ubatt_flags, (uVar3 & 4) == 0)) ||
         (uVar3 = v_misf_flags_b, (uVar3 & 0x80) == 0)) {
        uVar3 = 0x90;
      }
      else {
        uVar3 = 0x51;
      }
      uVar1 = v_misf_ubatt_flags;
      if ((uVar1 & 0x200) != 0) {
        uVar3 = uVar3 | 0x20;
      }
    }
    obd_fault_report_imm(0x79,uVar4,1);
    uVar4 = v_misf_flags_b;
    uVar2 = PSW;
    uVar1 = v_misf_flags_b;
    v_misf_flags_b = uVar1 & 0xffef | ((uVar2 & 0x40) >> 6) << 4;
    obd_fault_report_imm(0x7a,uVar5,1);
    uVar4 = v_misf_flags_b;
    uVar1 = PSW;
    uVar5 = v_misf_flags_b;
    v_misf_flags_b = uVar5 & 0xfff7 | ((uVar1 & 0x40) >> 6) << 3;
    obd_fault_report_imm(0x7b,uVar6,1);
    uVar4 = v_misf_flags_b;
    uVar6 = PSW;
    uVar5 = v_misf_flags_b;
    v_misf_flags_b = uVar5 & 0xffdf | ((uVar6 & 0x40) >> 6) << 5;
    obd_fault_report_imm(0x7c,uVar3,1);
    uVar4 = v_misf_flags_b;
    uVar6 = PSW;
    uVar5 = v_misf_flags_b;
    v_misf_flags_b = uVar5 & 0xffbf | uVar6 & 0x40;
  }
  return;
}


/* ---- disassembly ----
0cbb90  mov [-r0],r9
0cbb92  mov [-r0],r8
0cbb94  mov [-r0],r7
0cbb96  mov [-r0],r6
0cbb98  jb 0xfd36.0x0,0x0cbba0
0cbb9c  jmpa cc_UC,0x0cbc74
0cbba0  LAB_0cbba0: jnb 0xfd54.0xe,0x0cbbbc
0cbba4  jnb 0xfd0e.0xf,0x0cbbae
0cbba8  mov r7,#0x71
0cbbac  jmpr cc_UC,0x0cbbbe
0cbbae  LAB_0cbbae: mov r7,#0x90
0cbbb2  jnb 0xfd10.0x5,0x0cbbbe
0cbbb6  mov r7,#0xb0
0cbbba  jmpr cc_UC,0x0cbbbe
0cbbbc  LAB_0cbbbc: mov r7,#0x0
0cbbbe  LAB_0cbbbe: jnb 0xfd54.0xf,0x0cbbe2
0cbbc2  mov r8,#0x10
0cbbc6  jnb 0xfd10.0x6,0x0cbbe4
0cbbca  jnb 0xfd10.0x1,0x0cbbd4
0cbbce  mov r8,#0x51
0cbbd2  jmpr cc_UC,0x0cbbd8
0cbbd4  LAB_0cbbd4: mov r8,#0x90
0cbbd8  LAB_0cbbd8: jnb 0xfd10.0x7,0x0cbbe4
0cbbdc  or r8,#0x20
0cbbe0  jmpr cc_UC,0x0cbbe4
0cbbe2  LAB_0cbbe2: mov r8,#0x0
0cbbe4  LAB_0cbbe4: jnb 0xfd56.0x0,0x0cbc08
0cbbe8  mov r9,#0x10
0cbbec  jnb 0xfd10.0x8,0x0cbc0a
0cbbf0  jnb 0xfd10.0x2,0x0cbbfa
0cbbf4  mov r9,#0x51
0cbbf8  jmpr cc_UC,0x0cbbfe
0cbbfa  LAB_0cbbfa: mov r9,#0x90
0cbbfe  LAB_0cbbfe: jnb 0xfd10.0x9,0x0cbc0a
0cbc02  or r9,#0x20
0cbc06  jmpr cc_UC,0x0cbc0a
0cbc08  LAB_0cbc08: mov r9,#0x0
0cbc0a  LAB_0cbc0a: jnb 0xfd54.0xe,0x0cbc32
0cbc0e  jb 0xfd0e.0xf,0x0cbc1a
0cbc12  jb 0xfd10.0x1,0x0cbc1a
0cbc16  jnb 0xfd10.0x2,0x0cbc24
0cbc1a  LAB_0cbc1a: jnb 0xfd56.0x7,0x0cbc24
0cbc1e  mov r6,#0x51
0cbc22  jmpr cc_UC,0x0cbc28
0cbc24  LAB_0cbc24: mov r6,#0x90
0cbc28  LAB_0cbc28: jnb 0xfd10.0x9,0x0cbc34
0cbc2c  or r6,#0x20
0cbc30  jmpr cc_UC,0x0cbc34
0cbc32  LAB_0cbc32: mov r6,#0x0
0cbc34  LAB_0cbc34: mov r12,#0x79
0cbc38  mov r13,r7
0cbc3a  mov r14,#0x1
0cbc3c  calls 0x0ae4fc
0cbc40  bmov 0xfd56.0x4,0xff10.0x6
0cbc44  mov r12,#0x7a
0cbc48  mov r13,r8
0cbc4a  mov r14,#0x1
0cbc4c  calls 0x0ae4fc
0cbc50  bmov 0xfd56.0x3,0xff10.0x6
0cbc54  mov r12,#0x7b
0cbc58  mov r13,r9
0cbc5a  mov r14,#0x1
0cbc5c  calls 0x0ae4fc
0cbc60  bmov 0xfd56.0x5,0xff10.0x6
0cbc64  mov r12,#0x7c
0cbc68  mov r13,r6
0cbc6a  mov r14,#0x1
0cbc6c  calls 0x0ae4fc
0cbc70  bmov 0xfd56.0x6,0xff10.0x6
0cbc74  LAB_0cbc74: mov r6,[r0+]
0cbc76  mov r7,[r0+]
0cbc78  mov r8,[r0+]
0cbc7a  mov r9,[r0+]
0cbc7c  rets
*/
