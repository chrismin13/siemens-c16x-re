// sens_ect_circuit_diag @ 0d2b24  (188 bytes)

/* 100 ms (0d2992) & init (0d3512/0d35f4) ECT sensor circuit diag: checks ADC 0xF916 against 0xF1F48
   (open) / 0xF1F50 (short), reports OBD fault 0x32, sets 0xFD72.8 & status 0xE303 */

void sens_ect_circuit_diag(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  byte bVar5;
  
  sens_ect_circuit_inhibit();
  uVar2 = DAT_00fd72;
  if ((uVar2 & 0x400) == 0) {
    bVar5 = 0x10;
    uVar2 = DAT_00f916;
    if (DAT_0f1f48 < (uVar2 & 0x3ff)) {
      bVar5 = 0x11;
    }
    else if ((uVar2 & 0x3ff) < DAT_0f1f50) {
      bVar5 = 0x12;
    }
  }
  else {
    bVar5 = 0;
  }
  sVar1 = (short)(bVar5 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092510 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092510 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092510 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((bVar5 & 0xf) != 0)))) {
    obd_fault_report_deb(0x32,bVar5,DAT_0f1743,DAT_0f1799,1);
    uVar3 = PSW;
  }
  uVar3 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar3 = DAT_00fd72;
  uVar4 = PSW;
  uVar2 = DAT_00fd72;
  DAT_00fd72 = uVar2 & 0xfeff | ((uVar4 & 0x40) >> 6) << 8;
  v_ect_diag_st = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_092510 & 0x3fff) + 0xf0000) & 0xf;
  return;
}


/* ---- disassembly ----
0d2b24  mov [-r0],r9
0d2b26  mov [-r0],r6
0d2b28  calls 0x0d2c9a
0d2b2c  jb 0xfd72.0xa,0x0d2b54
0d2b30  movb RL6,#0x10
0d2b34  mov r9,0xf916
0d2b38  and r9,#0x3ff
0d2b3c  cmp r9,0x1f48
0d2b40  jmpr cc_ULE,0x0d2b48
0d2b42  movb RL6,#0x11
0d2b46  jmpr cc_UC,0x0d2b56
0d2b48  LAB_0d2b48: cmp r9,0x1f50
0d2b4c  jmpr cc_NC,0x0d2b56
0d2b4e  movb RL6,#0x12
0d2b52  jmpr cc_UC,0x0d2b56
0d2b54  LAB_0d2b54: movb RL6,#0x0
0d2b56  LAB_0d2b56: movbz r4,RL6
0d2b58  and r4,#0x10
0d2b5c  ashr r4,#0x4
0d2b5e  mov r5,0x6510
0d2b62  and r4,#0x1
0d2b64  shl r4,#0x4
0d2b66  mov r2,[r5]
0d2b68  and r2,#0xffef
0d2b6c  or r2,r4
0d2b6e  shr r4,#0x4
0d2b70  mov [r5],r2
0d2b72  cmp r4,#0x0
0d2b74  jmpr cc_EQ,0x0d2bb6
0d2b76  jmpr cc_UC,0x0d2b78
0d2b78  LAB_0d2b78: mov r4,0x6510
0d2b7c  mov r5,[r4]
0d2b7e  jnb r5.0x9,0x0d2b94
0d2b82  jmpr cc_UC,0x0d2b84
0d2b84  LAB_0d2b84: movbz r4,RL6
0d2b86  and r4,#0xf
0d2b8a  cmp r4,#0x0
0d2b8c  jmpr cc_NE,0x0d2b94
0d2b8e  jmpr cc_UC,0x0d2b90
0d2b90  LAB_0d2b90: movb RL4,#0x0
0d2b92  jmpr cc_UC,0x0d2bb2
0d2b94  LAB_0d2b94: mov r4,#0x1
0d2b96  mov [-r0],r4
0d2b98  mov r12,#0x32
0d2b9c  movbz r13,RL6
0d2b9e  movbz r14,0x1743
0d2ba2  movbz r15,0x1799
0d2ba6  calls 0x0ae28c
0d2baa  add r0,#0x2
0d2bac  movb RL4,#0x0
0d2bae  bmov r4.0x0,0xff10.0x6
0d2bb2  LAB_0d2bb2: movbs r4,RL4
0d2bb4  jmpr cc_UC,0x0d2bc2
0d2bb6  LAB_0d2bb6: mov r4,0x6510
0d2bba  mov r5,[r4]
0d2bbc  shr r5,#0x8
0d2bbe  and r5,#0x1
0d2bc0  mov r4,r5
0d2bc2  LAB_0d2bc2: cmp r4,#0x0
0d2bc4  bmovn 0xff10.0x6,0xff10.0x3
0d2bc8  bmov 0xfd72.0x8,0xff10.0x6
0d2bcc  mov r4,0x6510
0d2bd0  mov r5,[r4]
0d2bd2  and r5,#0xf
0d2bd6  movb 0xe303,RL5
0d2bda  mov r6,[r0+]
0d2bdc  mov r9,[r0+]
0d2bde  rets
*/
