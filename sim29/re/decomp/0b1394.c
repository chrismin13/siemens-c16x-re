// FUN_0b1394 @ 0b1394  (118 bytes)

void FUN_0b1394(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  uVar4 = DAT_00e2c0;
  uVar3 = DAT_00d046._1_1_;
  uVar3 = FUN_0978a6(0x6846,uVar4,uVar3);
  uVar2 = DAT_00d0d8;
  uVar4 = FUN_098116(0x6852,uVar2);
  uVar3 = FUN_098bdc(uVar3,uVar4);
  DAT_00c3d6 = uVar3;
  uVar1 = DAT_00ce28;
  if ((uVar1 & 1) == 0) {
    uVar1 = DAT_00cf0a;
    if ((uVar1 & 0x20) == 0) {
      uVar1 = DAT_00cf0a;
      if ((uVar1 & 0x10) == 0) {
        DAT_00e248 = 1;
      }
      else {
        DAT_00e248 = 4;
      }
    }
    else {
      DAT_00e248 = 8;
    }
  }
  else {
    DAT_00e248 = 2;
  }
  return;
}


/* ---- disassembly ----
0b1394  mov [-r0],r7
0b1396  mov [-r0],r6
0b1398  mov r12,#0x6846
0b139c  movbz r13,0xe2c0
0b13a0  movbz r14,0xd047
0b13a4  calls 0x0978a6
0b13a8  movb RL6,RL4
0b13aa  mov r12,#0x6852
0b13ae  mov r13,0xd0d8
0b13b2  calls 0x098116
0b13b6  movb RL7,RL4
0b13b8  movbz r12,RL6
0b13ba  movbz r13,RL7
0b13bc  calls 0x098bdc
0b13c0  movb 0xc3d6,RL4
0b13c4  mov r4,0xce28
0b13c8  and r4,#0x1
0b13ca  cmp r4,#0x0
0b13cc  jmpr cc_EQ,0x0b13d6
0b13ce  movb RL4,#0x2
0b13d0  movb 0xe248,RL4
0b13d4  jmpr cc_UC,0x0b1404
0b13d6  LAB_0b13d6: mov r4,0xcf0a
0b13da  and r4,#0x20
0b13de  cmp r4,#0x0
0b13e0  jmpr cc_EQ,0x0b13ea
0b13e2  movb RL4,#0x8
0b13e4  movb 0xe248,RL4
0b13e8  jmpr cc_UC,0x0b1404
0b13ea  LAB_0b13ea: mov r4,0xcf0a
0b13ee  and r4,#0x10
0b13f2  cmp r4,#0x0
0b13f4  jmpr cc_EQ,0x0b13fe
0b13f6  movb RL4,#0x4
0b13f8  movb 0xe248,RL4
0b13fc  jmpr cc_UC,0x0b1404
0b13fe  LAB_0b13fe: movb RL4,#0x1
0b1400  movb 0xe248,RL4
0b1404  LAB_0b1404: mov r6,[r0+]
0b1406  mov r7,[r0+]
0b1408  rets
*/
