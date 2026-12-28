// FUN_09e68e @ 09e68e  (308 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09e68e(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 uVar3;
  byte bVar4;
  short sVar5;
  undefined2 uVar6;
  ushort uVar7;
  
  bVar4 = DAT_00e02e;
  DAT_00e430 = (ushort)bVar4 << 2;
  uVar1 = DAT_00fd1a;
  if ((uVar1 & 1) != 0) {
    uVar7 = _DAT_0017ec / 3;
    uVar1 = DAT_00c92a;
    uVar2 = DAT_00c92a;
    if (uVar7 == uVar2 || uVar7 < uVar1) {
      uVar1 = DAT_00fd1a;
      DAT_00fd1a = uVar1 & 0xfbff;
      uVar7 = FUN_09854e(uVar7,_DAT_0017ee / 3);
      uVar1 = DAT_00c92a;
      uVar2 = DAT_00c92a;
      if (uVar7 == uVar2 || uVar7 < uVar1) {
        uVar1 = DAT_00fd30;
        if (((uVar1 & 0x400) == 0) || (uVar1 = DAT_00fd1a, (uVar1 & 0x200) != 0)) {
          uVar3 = DAT_00e026;
          DAT_00e02b = uVar3;
          uVar3 = DAT_00e026;
          DAT_00e02c = uVar3;
          DAT_00e432 = 4;
        }
        else {
          FUN_09e7fa();
          DAT_00e432 = 3;
        }
      }
      else {
        uVar6 = DAT_00e430;
        sVar5 = FUN_09909e(uVar6,_DAT_002138);
        uVar6 = DAT_00e42a;
        uVar6 = FUN_09854e((ushort)(sVar5 << 6) / _DAT_0017ee,uVar6);
        bVar4 = DAT_00e02e;
        uVar6 = FUN_0989c6(uVar6,(ushort)bVar4 << 8);
        DAT_00e42a = uVar6;
        DAT_00e432 = 2;
        uVar1 = DAT_00fd30;
        if (((uVar1 & 0x400) == 0) || (uVar1 = DAT_00fd1a, (uVar1 & 0x200) != 0)) {
          uVar3 = DAT_00e026;
          DAT_00e02b = uVar3;
          uVar3 = DAT_00e026;
          DAT_00e02c = uVar3;
        }
        else {
          FUN_09e7fa();
        }
      }
    }
    else {
      DAT_00e432 = 1;
      uVar1 = DAT_00fd1a;
      DAT_00fd1a = uVar1 | 0x400;
      DAT_00e02d = 0;
    }
    sVar5 = DAT_00e432;
    if (sVar5 == 1) {
      DAT_00e428 = _DAT_002136;
    }
    else if (sVar5 == 2) {
      uVar1 = DAT_00e42a;
      DAT_00e428 = uVar1 >> 6;
    }
    else if (sVar5 == 3) {
      uVar6 = DAT_00e42c;
      DAT_00e428 = uVar6;
    }
    else if (sVar5 == 4) {
      uVar6 = DAT_00e430;
      DAT_00e428 = uVar6;
    }
    else {
      uVar6 = DAT_00e430;
      DAT_00e428 = uVar6;
    }
  }
  return;
}


/* ---- disassembly ----
09e68e  mov [-r0],r9
09e690  mov [-r0],r8
09e692  mov [-r0],r6
09e694  movbz r4,0xe02e
09e698  shl r4,#0x2
09e69a  mov 0xe430,r4
09e69e  jb 0xfd1a.0x0,0x09e6a6
09e6a2  jmpa cc_UC,0x09e7ba
09e6a6  LAB_09e6a6: mov r6,0x17ec
09e6aa  mov r5,#0x3
09e6ac  mov 0xfe0e,r6
09e6b0  divu r5
09e6b2  mov r6,0xfe0e
09e6b6  cmp r6,0xc92a
09e6ba  jmpr cc_ULE,0x09e6ca
09e6bc  mov r2,#0x1
09e6be  mov 0xe432,r2
09e6c2  bset 0xfd1a.0xa
09e6c4  movb 0xe02d,0xff1c
09e6c8  jmpr cc_UC,0x09e772
09e6ca  LAB_09e6ca: bclr 0xfd1a.0xa
09e6cc  mov r12,r6
09e6ce  mov r13,0x17ee
09e6d2  mov r4,#0x3
09e6d4  mov 0xfe0e,r13
09e6d8  divu r4
09e6da  mov r13,0xfe0e
09e6de  calls 0x09854e
09e6e2  cmp r4,0xc92a
09e6e6  jmpr cc_ULE,0x09e748
09e6e8  mov r12,0xe430
09e6ec  mov r13,0x2138
09e6f0  calls 0x09909e
09e6f4  mov r9,r4
09e6f6  mov r8,r9
09e6f8  shl r8,#0x6
09e6fa  mov r4,0x17ee
09e6fe  mov 0xfe0e,r8
09e702  divu r4
09e704  mov r8,0xfe0e
09e708  mov r12,r8
09e70a  mov r13,0xe42a
09e70e  calls 0x09854e
09e712  mov r12,r4
09e714  movbz r13,0xe02e
09e718  shl r13,#0x8
09e71a  calls 0x0989c6
09e71e  mov 0xe42a,r4
09e722  mov r5,#0x2
09e724  mov 0xe432,r5
09e728  jnb 0xfd30.0xa,0x09e736
09e72c  jb 0xfd1a.0x9,0x09e736
09e730  calls 0x09e7fa
09e734  jmpr cc_UC,0x09e772
09e736  LAB_09e736: movb RL4,0xe026
09e73a  movb 0xe02b,RL4
09e73e  movb RL5,0xe026
09e742  movb 0xe02c,RL5
09e746  jmpr cc_UC,0x09e772
09e748  LAB_09e748: jnb 0xfd30.0xa,0x09e75c
09e74c  jb 0xfd1a.0x9,0x09e75c
09e750  calls 0x09e7fa
09e754  mov r4,#0x3
09e756  mov 0xe432,r4
09e75a  jmpr cc_UC,0x09e772
09e75c  LAB_09e75c: movb RL4,0xe026
09e760  movb 0xe02b,RL4
09e764  movb RL5,0xe026
09e768  movb 0xe02c,RL5
09e76c  mov r4,#0x4
09e76e  mov 0xe432,r4
09e772  LAB_09e772: mov r4,0xe432
09e776  cmp r4,#0x1
09e778  jmpr cc_EQ,0x09e7b2
09e77a  cmp r4,#0x2
09e77c  jmpr cc_EQ,0x09e788
09e77e  cmp r4,#0x3
09e780  jmpr cc_EQ,0x09e794
09e782  cmp r4,#0x4
09e784  jmpr cc_EQ,0x09e79e
09e786  jmpr cc_UC,0x09e7a8
09e788  LAB_09e788: mov r4,0xe42a
09e78c  shr r4,#0x6
09e78e  mov 0xe428,r4
09e792  jmpr cc_UC,0x09e7ba
09e794  LAB_09e794: mov r4,0xe42c
09e798  mov 0xe428,r4
09e79c  jmpr cc_UC,0x09e7ba
09e79e  LAB_09e79e: mov r4,0xe430
09e7a2  mov 0xe428,r4
09e7a6  jmpr cc_UC,0x09e7ba
09e7a8  LAB_09e7a8: mov r4,0xe430
09e7ac  mov 0xe428,r4
09e7b0  jmpr cc_UC,0x09e7ba
09e7b2  LAB_09e7b2: mov r4,0x2136
09e7b6  mov 0xe428,r4
09e7ba  LAB_09e7ba: mov r6,[r0+]
09e7bc  mov r8,[r0+]
09e7be  mov r9,[r0+]
09e7c0  rets
*/
