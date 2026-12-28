// FUN_0a696c @ 0a696c  (114 bytes)

void FUN_0a696c(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  
  cVar1 = DAT_00c938;
  if (cVar1 == '\x06') {
    uVar2 = DAT_00c93e;
    uVar3 = DAT_00c93f;
    uVar4 = DAT_00c946;
    DAT_00c946 = uVar4 | 1;
    uVar6 = FUN_098e44(CONCAT11(uVar2,uVar3),0,CONCAT11(uVar2,uVar3));
    uVar5 = FUN_09888e((short)uVar6,(short)((uint)uVar6 >> 0x10),0x3c00);
    DAT_00c962 = uVar5;
  }
  uVar4 = DAT_00fd22;
  if ((uVar4 & 0x400) == 0) {
    DAT_00f3d9 = DAT_00c938;
    DAT_00f3da = DAT_00c939;
    DAT_00f3db = DAT_00c93a;
    DAT_00f3dc = DAT_00c93b;
    DAT_00f3dd = DAT_00c93c;
    DAT_00f3de = DAT_00c93d;
    FUN_0b4710();
  }
  return;
}


/* ---- disassembly ----
0a696c  mov [-r0],r9
0a696e  movb RL4,0xc938
0a6972  cmpb RL4,#0x6
0a6974  jmpr cc_NE,0x0a69a2
0a6976  movbz r9,0xc93e
0a697a  shl r9,#0x8
0a697c  movbz r4,0xc93f
0a6980  or r9,r4
0a6982  mov r4,#0x1
0a6984  or 0xc946,r4
0a6988  mov r12,r9
0a698a  mov r13,#0x0
0a698c  mov r14,r9
0a698e  calls 0x098e44
0a6992  mov r12,r4
0a6994  mov r13,r5
0a6996  mov r14,#0x3c00
0a699a  calls 0x09888e
0a699e  mov 0xc962,r4
0a69a2  LAB_0a69a2: jb 0xfd22.0xa,0x0a69da
0a69a6  movb RL4,0xc938
0a69aa  movb 0xf3d9,RL4
0a69ae  movb RL5,0xc939
0a69b2  movb 0xf3da,RL5
0a69b6  movb RL3,0xc93a
0a69ba  movb 0xf3db,RL3
0a69be  movb RL2,0xc93b
0a69c2  movb 0xf3dc,RL2
0a69c6  movb RL1,0xc93c
0a69ca  movb 0xf3dd,RL1
0a69ce  movb RL4,0xc93d
0a69d2  movb 0xf3de,RL4
0a69d6  calls 0x0b4710
0a69da  LAB_0a69da: mov r9,[r0+]
0a69dc  rets
*/
