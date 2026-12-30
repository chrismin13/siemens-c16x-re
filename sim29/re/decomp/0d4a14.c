// sens_iat_circuit_diag @ 0d4a14  (188 bytes)

/* 100 ms (0d2992) & init (0d3512/0d35f4) IAT sensor circuit diag: checks mux ADC v_adc_mux against
   0xF2006 (open) / 0xF200C (short), reports OBD fault 0x34, sets 0xFD78.1 & status 0xE321 */

void sens_iat_circuit_diag(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  byte bVar5;
  
  sens_iat_circuit_inhibit();
  uVar2 = DAT_00fd78;
  if ((uVar2 & 4) == 0) {
    bVar5 = 0x10;
    uVar2 = v_adc_mux;
    if (DAT_0f2006 < (uVar2 & 0x3ff)) {
      bVar5 = 0x11;
    }
    else if ((uVar2 & 0x3ff) < DAT_0f200c) {
      bVar5 = 0x12;
    }
  }
  else {
    bVar5 = 0;
  }
  sVar1 = (short)(bVar5 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092524 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092524 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092524 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((bVar5 & 0xf) != 0)))) {
    obd_fault_report_deb(0x34,bVar5,DAT_0f1745,DAT_0f179b,1);
    uVar3 = PSW;
  }
  uVar3 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar3 = DAT_00fd78;
  uVar4 = PSW;
  uVar2 = DAT_00fd78;
  DAT_00fd78 = uVar2 & 0xfffd | ((uVar4 & 0x40) >> 6) << 1;
  v_iat_diag_st = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_092524 & 0x3fff) + 0xf0000) & 0xf;
  return;
}


/* ---- disassembly ----
0d4a14  mov [-r0],r9
0d4a16  mov [-r0],r6
0d4a18  calls 0x0d4ad0
0d4a1c  jb 0xfd78.0x2,0x0d4a44
0d4a20  movb RL6,#0x10
0d4a24  mov r9,0xf914
0d4a28  and r9,#0x3ff
0d4a2c  cmp r9,0x2006
0d4a30  jmpr cc_ULE,0x0d4a38
0d4a32  movb RL6,#0x11
0d4a36  jmpr cc_UC,0x0d4a46
0d4a38  LAB_0d4a38: cmp r9,0x200c
0d4a3c  jmpr cc_NC,0x0d4a46
0d4a3e  movb RL6,#0x12
0d4a42  jmpr cc_UC,0x0d4a46
0d4a44  LAB_0d4a44: movb RL6,#0x0
0d4a46  LAB_0d4a46: movbz r4,RL6
0d4a48  and r4,#0x10
0d4a4c  ashr r4,#0x4
0d4a4e  mov r5,0x6524
0d4a52  and r4,#0x1
0d4a54  shl r4,#0x4
0d4a56  mov r2,[r5]
0d4a58  and r2,#0xffef
0d4a5c  or r2,r4
0d4a5e  shr r4,#0x4
0d4a60  mov [r5],r2
0d4a62  cmp r4,#0x0
0d4a64  jmpr cc_EQ,0x0d4aa6
0d4a66  jmpr cc_UC,0x0d4a68
0d4a68  LAB_0d4a68: mov r4,0x6524
0d4a6c  mov r5,[r4]
0d4a6e  jnb r5.0x9,0x0d4a84
0d4a72  jmpr cc_UC,0x0d4a74
0d4a74  LAB_0d4a74: movbz r4,RL6
0d4a76  and r4,#0xf
0d4a7a  cmp r4,#0x0
0d4a7c  jmpr cc_NE,0x0d4a84
0d4a7e  jmpr cc_UC,0x0d4a80
0d4a80  LAB_0d4a80: movb RL4,#0x0
0d4a82  jmpr cc_UC,0x0d4aa2
0d4a84  LAB_0d4a84: mov r4,#0x1
0d4a86  mov [-r0],r4
0d4a88  mov r12,#0x34
0d4a8c  movbz r13,RL6
0d4a8e  movbz r14,0x1745
0d4a92  movbz r15,0x179b
0d4a96  calls 0x0ae28c
0d4a9a  add r0,#0x2
0d4a9c  movb RL4,#0x0
0d4a9e  bmov r4.0x0,0xff10.0x6
0d4aa2  LAB_0d4aa2: movbs r4,RL4
0d4aa4  jmpr cc_UC,0x0d4ab2
0d4aa6  LAB_0d4aa6: mov r4,0x6524
0d4aaa  mov r5,[r4]
0d4aac  shr r5,#0x8
0d4aae  and r5,#0x1
0d4ab0  mov r4,r5
0d4ab2  LAB_0d4ab2: cmp r4,#0x0
0d4ab4  bmovn 0xff10.0x6,0xff10.0x3
0d4ab8  bmov 0xfd78.0x1,0xff10.0x6
0d4abc  mov r4,0x6524
0d4ac0  mov r5,[r4]
0d4ac2  and r5,#0xf
0d4ac6  movb 0xe321,RL5
0d4aca  mov r6,[r0+]
0d4acc  mov r9,[r0+]
0d4ace  rets
*/
