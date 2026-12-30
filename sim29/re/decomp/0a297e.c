// kwp_upload_chunk_send @ 0a297e  (120 bytes)

/* KWP $36 TransferData upload packer: copies up to 0x87 bytes from far address 0xC074:0xC076 into
   $76 response buffer 0xC171, decrements remaining 0xC078:0xC07A, sets 0xFD08.0 at end */

void kwp_upload_chunk_send(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  v_kwp_tx_buf = 0x76;
  uVar2 = DAT_00c078;
  uVar6 = DAT_00c07a;
  if (uVar6 == uVar2 < 0x87 && uVar2 == 0x87 || uVar6 == 0 && uVar2 < 0x87) {
    uVar5 = DAT_00c078;
    uVar1 = DAT_00c074;
    uVar3 = DAT_00c076;
    lib_rt_memcpy_huge_to_near(0xc171,uVar1,uVar3,uVar5);
    sVar4 = DAT_00c078;
    v_kwp_tx_len = sVar4 + 1;
    uVar2 = v_kwp_xfer_flags;
    v_kwp_xfer_flags = uVar2 | 1;
  }
  else {
    uVar1 = DAT_00c074;
    uVar3 = DAT_00c076;
    lib_rt_memcpy_huge_to_near(0xc171,uVar1,uVar3,0x87);
    uVar2 = DAT_00c078;
    DAT_00c078 = uVar2 - 0x87;
    sVar4 = DAT_00c07a;
    DAT_00c07a = sVar4 - (ushort)(uVar2 < 0x87);
    uVar2 = DAT_00c074;
    DAT_00c074 = uVar2 + 0x87;
    sVar4 = DAT_00c076;
    DAT_00c076 = sVar4 + (ushort)(0xff78 < uVar2);
    v_kwp_tx_len = 0x88;
  }
  uVar2 = v_kwp_flags;
  v_kwp_flags = uVar2 | 0x20;
  return;
}


/* ---- disassembly ----
0a297e  mov [-r0],r9
0a2980  movb RL4,#0x76
0a2984  movb 0xc170,RL4
0a2988  mov r4,0xc078
0a298c  mov r5,0xc07a
0a2990  sub r4,#0x87
0a2994  subc r5,#0x0
0a2996  jmpr cc_ULE,0x0a29ce
0a2998  mov r9,#0x87
0a299c  mov r12,#0xc171
0a29a0  mov r13,0xc074
0a29a4  mov r14,0xc076
0a29a8  mov r15,r9
0a29aa  calls 0x0df57c
0a29ae  mov r4,#0x87
0a29b2  mov r5,#0x0
0a29b4  sub 0xc078,r4
0a29b8  subc 0xc07a,r5
0a29bc  add 0xc074,r4
0a29c0  addc 0xc076,r5
0a29c4  mov r4,#0x88
0a29c8  mov 0xc10e,r4
0a29cc  jmpr cc_UC,0x0a29f0
0a29ce  LAB_0a29ce: mov r9,0xc078
0a29d2  mov r12,#0xc171
0a29d6  mov r13,0xc074
0a29da  mov r14,0xc076
0a29de  mov r15,r9
0a29e0  calls 0x0df57c
0a29e4  mov r4,0xc078
0a29e8  add r4,#0x1
0a29ea  mov 0xc10e,r4
0a29ee  bset 0xfd08.0x0
0a29f0  LAB_0a29f0: bset 0xfd06.0x5
0a29f2  mov r9,[r0+]
0a29f4  rets
*/
