// FUN_0dc790 @ 0dc790  (192 bytes)

void FUN_0dc790(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  byte bVar3;
  char cVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar5 = DAT_00fd8e;
  if (((uVar5 & 0x10) != 0) &&
     (((cVar4 = DAT_00e3a7, cVar4 != '\0' || (cVar4 = DAT_00e3a8, cVar4 != '\0')) ||
      (cVar4 = DAT_00e3a9, cVar4 != '\0')))) {
    cVar4 = DAT_00e3a7;
    if (cVar4 != '\0') {
      DAT_00e3a7 = cVar4 + -1;
    }
    cVar4 = DAT_00e3a8;
    if (cVar4 != '\0') {
      DAT_00e3a8 = cVar4 + -1;
    }
    cVar4 = DAT_00e3a9;
    if (cVar4 != '\0') {
      DAT_00e3a9 = cVar4 + -1;
    }
  }
  bVar3 = DAT_00e3a4;
  if (7 < bVar3) {
    DAT_00e3a4 = 0;
    FUN_0dccaa();
    uVar1 = DAT_00e2c0;
    FUN_0973ea(0x13b8,0x3d,uVar1);
    uVar1 = DAT_00e30e;
    FUN_09738c(0x1607,0x3d,uVar1);
    bVar3 = DAT_00e3a4;
    if (bVar3 < 8) {
                    /* WARNING: Could not emulate address calculation at 0x0dcaf6 */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)((ushort)bVar3 * 2 + 0x7bba & 0x3fff) | 0xd0000))();
      return;
    }
    DAT_00e3a4 = 0;
    uVar2 = DAT_00d102;
    DAT_00d498 = uVar2;
    uVar1 = DAT_00cb92;
    DAT_00e3b1 = uVar1;
    uVar1 = DAT_00cca8;
    DAT_00e3b4 = uVar1;
    uVar5 = DAT_00fd8e;
    uVar6 = DAT_00fd8e;
    DAT_00fd8e = uVar6 & 0xffef | ((uVar5 & 0x10) >> 4 ^ 1) << 4;
    uVar2 = DAT_00fd8c;
    uVar5 = DAT_00fd30;
    uVar6 = DAT_00fd8c;
    DAT_00fd8c = uVar6 & 0xbfff | ((uVar5 & 0x400) >> 10) << 0xe;
    return;
  }
                    /* WARNING: Could not emulate address calculation at 0x0dc7e8 */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)((ushort)bVar3 * 2 + 0x7baa & 0x3fff) | 0xd0000))();
  return;
}


/* ---- disassembly ----
0dc790  jnb 0xfd8e.0x4,0x0dc7d6
0dc794  movb RL4,0xe3a7
0dc798  cmpb RL4,#0x0
0dc79a  jmpr cc_NE,0x0dc7ac
0dc79c  movb RL5,0xe3a8
0dc7a0  cmpb RL5,#0x0
0dc7a2  jmpr cc_NE,0x0dc7ac
0dc7a4  movb RL3,0xe3a9
0dc7a8  cmpb RL3,#0x0
0dc7aa  jmpr cc_EQ,0x0dc7d6
0dc7ac  LAB_0dc7ac: movb RL4,0xe3a7
0dc7b0  cmpb RL4,#0x0
0dc7b2  jmpr cc_EQ,0x0dc7ba
0dc7b4  subb RL4,#0x1
0dc7b6  movb 0xe3a7,RL4
0dc7ba  LAB_0dc7ba: movb RL4,0xe3a8
0dc7be  cmpb RL4,#0x0
0dc7c0  jmpr cc_EQ,0x0dc7c8
0dc7c2  subb RL4,#0x1
0dc7c4  movb 0xe3a8,RL4
0dc7c8  LAB_0dc7c8: movb RL4,0xe3a9
0dc7cc  cmpb RL4,#0x0
0dc7ce  jmpr cc_EQ,0x0dc7d6
0dc7d0  subb RL4,#0x1
0dc7d2  movb 0xe3a9,RL4
0dc7d6  LAB_0dc7d6: movb RL4,0xe3a4
0dc7da  cmpb RL4,#0x7
0dc7dc  jmpa cc_UGT,0x0dcabc
0dc7e0  movbz r4,RL4
0dc7e2  shl r4,#0x1
0dc7e4  add r4,#0x7baa
0dc7e8  mov r4,[r4]
0dc7ea  jmpi cc_UC,[r4]
0dcabc  LAB_0dcabc: movb 0xe3a4,0xff1c
0dcac0  calla cc_UC,0x0dccaa
0dcac4  mov r12,#0x13b8
0dcac8  mov r13,#0x3d
0dcacc  movbz r14,0xe2c0
0dcad0  calls 0x0973ea
0dcad4  mov r12,#0x1607
0dcad8  mov r13,#0x3d
0dcadc  movbz r14,0xe30e
0dcae0  calls 0x09738c
0dcae4  movb RL4,0xe3a4
0dcae8  cmpb RL4,#0x7
0dcaea  jmpa cc_UGT,0x0dcc84
0dcaee  movbz r4,RL4
0dcaf0  shl r4,#0x1
0dcaf2  add r4,#0x7bba
0dcaf6  mov r4,[r4]
0dcaf8  jmpi cc_UC,[r4]
0dcc84  LAB_0dcc84: movb 0xe3a4,0xff1c
0dcc88  mov r4,0xd102
0dcc8c  mov 0xd498,r4
0dcc90  movb RL4,0xcb92
0dcc94  movb 0xe3b1,RL4
0dcc98  movb RL5,0xcca8
0dcc9c  movb 0xe3b4,RL5
0dcca0  bxor 0xfd8e.0x4,0xfd1e.0x0
0dcca4  bmov 0xfd8c.0xe,0xfd30.0xa
0dcca8  rets
*/
