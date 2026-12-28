// FUN_0d636e @ 0d636e  (64 bytes)

void FUN_0d636e(void)

{
  undefined2 uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  DAT_00f6f4 = 0x3ff;
  DAT_00f6f6 = 0x3ff;
  uVar4 = DAT_00d2f6;
  DAT_00f409 = (undefined1)(uVar4 >> 2);
  sVar2 = DAT_00d2f8;
  DAT_00f40b = (undefined1)(0x3ffU - sVar2 >> 2);
  uVar1 = DAT_00d2f6;
  uVar3 = DAT_00e780;
  DAT_00f40a = DAT_00f409;
  uVar4 = FUN_09909e(uVar1,uVar3);
  DAT_00f40c = (char)(uVar4 >> 2);
  return;
}


/* ---- disassembly ----
0d636e  mov r4,#0x3ff
0d6372  mov 0xf6f4,r4
0d6376  mov r5,#0x3ff
0d637a  mov 0xf6f6,r5
0d637e  mov r2,0xd2f6
0d6382  shr r2,#0x2
0d6384  movb 0xf40a,RL2
0d6388  movb 0xf409,RL2
0d638c  mov r2,#0x3ff
0d6390  sub r2,0xd2f8
0d6394  shr r2,#0x2
0d6396  movb 0xf40b,RL2
0d639a  mov r12,0xd2f6
0d639e  mov r13,0xe780
0d63a2  calls 0x09909e
0d63a6  shr r4,#0x2
0d63a8  movb 0xf40c,RL4
0d63ac  rets
*/
