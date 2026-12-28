// FUN_0a9b52 @ 0a9b52  (218 bytes)

void FUN_0a9b52(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined2 uVar7;
  
  uVar5 = DAT_00fd2a;
  if ((uVar5 & 4) != 0) {
    FUN_0a9284();
  }
  uVar5 = DAT_00fd2a;
  uVar6 = DAT_00fd2a;
  DAT_00fd2a = uVar6 & 0xfffb | ((uVar5 & 4) >> 2 ^ 1) << 2;
  uVar4 = DAT_00e2c0;
  uVar1 = DAT_00d046._1_1_;
  uVar7 = FUN_097e3e(0x5e2e,uVar4,uVar1);
  DAT_00c9fc = uVar7;
  if (DAT_00227e == '\0') {
    uVar7 = DAT_00ce74;
    DAT_00c9f8 = uVar7;
    uVar7 = DAT_00d0fc;
    DAT_00ca10 = uVar7;
  }
  else {
    uVar7 = DAT_00ce74;
    DAT_00c9f8 = uVar7;
    uVar7 = DAT_00d0fc;
    DAT_00ca10 = uVar7;
  }
  bVar2 = DAT_00e0e9;
  if (bVar2 < 8) {
                    /* WARNING: Could not emulate address calculation at 0x0a9bb0 */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)((ushort)bVar2 * 2 + 0x5e66 & 0x3fff) | 0xa0000))();
    return;
  }
  DAT_00e0e9 = 2;
  DAT_00e0ea = 0;
  DAT_00e0eb = 0;
  uVar5 = DAT_00fd2a;
  DAT_00fd2a = uVar5 | 0x100;
  cVar3 = DAT_00e0ea;
  if (cVar3 == '\0') {
    bVar2 = DAT_00e0e9;
    if (bVar2 < 8) {
                    /* WARNING: Could not emulate address calculation at 0x0aa110 */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)((ushort)bVar2 * 2 + 0x5e76 & 0x3fff) | 0xa0000))();
      return;
    }
    DAT_00c9f4 = 0;
    DAT_00c9f0 = 0;
    DAT_00c9fa = 0;
  }
  else {
    cVar3 = DAT_00e0e9;
    if ((cVar3 == '\x01') &&
       ((uVar5 = DAT_00fd3e, (uVar5 & 0x20) != 0 || (uVar5 = DAT_00fd28, (uVar5 & 0x40) != 0)))) {
      DAT_00c9f4 = 0;
      uVar5 = DAT_00fd2a;
      DAT_00fd2a = uVar5 | 0x100;
    }
    cVar3 = DAT_00e0ea;
    if ((byte)(cVar3 - 1U) < 0xb) {
                    /* WARNING: Could not emulate address calculation at 0x0aa37a */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)((ushort)(byte)(cVar3 - 1U) * 2 + 0x5e86 & 0x3fff) | 0xa0000))();
      return;
    }
    DAT_00ca0c = 0;
    DAT_00c9fa = 0;
  }
  return;
}


/* ---- disassembly ----
0a9b52  mov [-r0],r9
0a9b54  jnb 0xfd2a.0x2,0x0a9b5c
0a9b58  calls 0x0a9284
0a9b5c  LAB_0a9b5c: bxor 0xfd2a.0x2,0xfd1e.0x0
0a9b60  mov r12,#0x5e2e
0a9b64  movbz r13,0xe2c0
0a9b68  movbz r14,0xd047
0a9b6c  calls 0x097e3e
0a9b70  mov 0xc9fc,r4
0a9b74  movb RL4,0x227e
0a9b78  cmpb RL4,#0x0
0a9b7a  jmpr cc_NE,0x0a9b8e
0a9b7c  mov r4,0xce74
0a9b80  mov 0xc9f8,r4
0a9b84  mov r5,0xd0fc
0a9b88  mov 0xca10,r5
0a9b8c  jmpr cc_UC,0x0a9b9e
0a9b8e  LAB_0a9b8e: mov r4,0xce74
0a9b92  mov 0xc9f8,r4
0a9b96  mov r5,0xd0fc
0a9b9a  mov 0xca10,r5
0a9b9e  LAB_0a9b9e: movb RL4,0xe0e9
0a9ba2  cmpb RL4,#0x7
0a9ba4  jmpa cc_UGT,0x0aa0e4
0a9ba8  movbz r4,RL4
0a9baa  shl r4,#0x1
0a9bac  add r4,#0x5e66
0a9bb0  mov r4,[r4]
0a9bb2  jmpi cc_UC,[r4]
0aa0e4  LAB_0aa0e4: movb RL4,#0x2
0aa0e6  movb 0xe0e9,RL4
0aa0ea  movb 0xe0ea,0xff1c
0aa0ee  movb 0xe0eb,0xff1c
0aa0f2  bset 0xfd2a.0x8
0aa0f4  movb RL4,0xe0ea
0aa0f8  cmpb RL4,#0x0
0aa0fa  jmpa cc_NE,0x0aa350
0aa0fe  movb RL5,0xe0e9
0aa102  cmpb RL5,#0x7
0aa104  jmpa cc_UGT,0x0aa342
0aa108  movbz r5,RL5
0aa10a  shl r5,#0x1
0aa10c  add r5,#0x5e76
0aa110  mov r5,[r5]
0aa112  jmpi cc_UC,[r5]
0aa342  LAB_0aa342: mov 0xc9f4,0xff1c
0aa346  mov 0xc9f0,0xff1c
0aa34a  mov 0xc9fa,0xff1c
0aa34e  jmpr cc_UC,0x0aa3a6
0aa350  LAB_0aa350: movb RL4,0xe0e9
0aa354  cmpb RL4,#0x1
0aa356  jmpr cc_NE,0x0aa366
0aa358  jb 0xfd3e.0x5,0x0aa360
0aa35c  jnb 0xfd28.0x6,0x0aa366
0aa360  LAB_0aa360: mov 0xc9f4,0xff1c
0aa364  bset 0xfd2a.0x8
0aa366  LAB_0aa366: movb RL4,0xe0ea
0aa36a  subb RL4,#0x1
0aa36c  cmpb RL4,#0xa
0aa370  jmpr cc_UGT,0x0aa39e
0aa372  movbz r4,RL4
0aa374  shl r4,#0x1
0aa376  add r4,#0x5e86
0aa37a  mov r4,[r4]
0aa37c  jmpi cc_UC,[r4]
0aa39e  LAB_0aa39e: mov 0xca0c,0xff1c
0aa3a2  mov 0xc9fa,0xff1c
0aa3a6  LAB_0aa3a6: mov r9,[r0+]
0aa3a8  rets
*/
