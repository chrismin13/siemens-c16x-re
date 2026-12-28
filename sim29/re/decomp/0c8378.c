// FUN_0c8378 @ 0c8378  (102 bytes)

void FUN_0c8378(void)

{
  short sVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  undefined2 uVar5;
  
  uVar4 = DAT_00fd4e;
  if ((uVar4 & 2) != 0) {
    uVar5 = DAT_00c33a;
    uVar2 = DAT_00d084;
    uVar5 = FUN_09905a(uVar5,uVar2);
    DAT_00d09c = uVar5;
    uVar4 = DAT_00fd4e;
    if ((uVar4 & 0x1000) != 0) {
      uVar2 = DAT_00c33c;
      uVar5 = DAT_00c33a;
      uVar5 = FUN_0985e2(uVar2,uVar5,(ushort)DAT_0018c7 << 8);
      DAT_00c33c = uVar5;
    }
  }
  sVar1 = DAT_00c33a;
  sVar3 = DAT_00d084;
  DAT_00c33a = (sVar1 >> 1) + (sVar3 >> 1);
  sVar1 = DAT_00c33e;
  sVar3 = DAT_00d086;
  DAT_00c33e = (sVar1 >> 1) + (sVar3 >> 1);
  sVar1 = DAT_00c33c;
  sVar3 = DAT_00d088;
  DAT_00c33c = (sVar1 >> 1) + (sVar3 >> 1);
  return;
}


/* ---- disassembly ----
0c8378  jnb 0xfd4e.0x1,0x0c83a6
0c837c  mov r12,0xc33a
0c8380  mov r13,0xd084
0c8384  calls 0x09905a
0c8388  mov 0xd09c,r4
0c838c  jnb 0xfd4e.0xc,0x0c83a6
0c8390  mov r12,0xc33c
0c8394  mov r13,0xc33a
0c8398  movbz r14,0x18c7
0c839c  shl r14,#0x8
0c839e  calls 0x0985e2
0c83a2  mov 0xc33c,r4
0c83a6  LAB_0c83a6: mov r4,0xc33a
0c83aa  ashr r4,#0x1
0c83ac  mov r5,0xd084
0c83b0  ashr r5,#0x1
0c83b2  add r4,r5
0c83b4  mov 0xc33a,r4
0c83b8  mov r5,0xc33e
0c83bc  ashr r5,#0x1
0c83be  mov r2,0xd086
0c83c2  ashr r2,#0x1
0c83c4  add r5,r2
0c83c6  mov 0xc33e,r5
0c83ca  mov r2,0xc33c
0c83ce  ashr r2,#0x1
0c83d0  mov r3,0xd088
0c83d4  ashr r3,#0x1
0c83d6  add r2,r3
0c83d8  mov 0xc33c,r2
0c83dc  rets
*/
