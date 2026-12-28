// FUN_0c22c4 @ 0c22c4  (174 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0c22c4(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  
  DAT_00cdf8 = 0;
  uVar4 = DAT_00fd0e;
  if (((((((uVar4 & 0x2000) == 0) && (uVar4 = DAT_00fd46, (uVar4 & 0x80) == 0)) &&
        (bVar2 = DAT_00e2c0, bVar2 <= DAT_001aa9)) &&
       ((DAT_001aaa <= bVar2 && (bVar2 = DAT_00e254, DAT_001aa8 < bVar2)))) &&
      ((uVar4 = DAT_00cdfa, uVar4 < _DAT_001aa6 &&
       ((bVar2 = DAT_00e30e, DAT_001aab <= bVar2 && (cVar1 = DAT_00e20c, cVar1 == '\0')))))) &&
     (uVar4 = DAT_00fd46, (uVar4 & 0x8000) != 0)) {
    uVar4 = DAT_00fd46;
    DAT_00fd46 = uVar4 | 0x4000;
    uVar4 = (short)&UNK_00e20d + (ushort)DAT_00f429;
    if (*(char *)(uint3)uVar4 != '\0') {
      *(char *)(uint3)uVar4 = *(char *)(uint3)uVar4 + -1;
    }
    if (*(char *)(uint3)uVar4 == '\0') {
      *(undefined1 *)(uint3)uVar4 = DAT_001aa4;
      uVar3 = FUN_098ffa(*(undefined2 *)(uint3)((short)&DAT_00ce04 + (ushort)DAT_00f429 * 2),
                         _DAT_001aa0);
      uVar4 = uVar3;
      if ((short)uVar3 < 0) {
        uVar4 = -uVar3;
      }
      if (_DAT_001aac < uVar4) {
        DAT_00cdf8 = uVar3;
      }
    }
  }
  else {
    uVar4 = DAT_00fd46;
    DAT_00fd46 = uVar4 & 0xbfff;
    *(undefined1 *)(uint3)((short)&UNK_00e20d + (ushort)DAT_00f429) = DAT_001aa4;
  }
  return;
}


/* ---- disassembly ----
0c22c4  mov [-r0],r9
0c22c6  mov [-r0],r6
0c22c8  mov 0xcdf8,0xff1c
0c22cc  jb 0xfd0e.0xd,0x0c235e
0c22d0  jb 0xfd46.0x7,0x0c235e
0c22d4  movb RL4,0xe2c0
0c22d8  cmpb RL4,0x1aa9
0c22dc  jmpr cc_UGT,0x0c235e
0c22de  cmpb RL4,0x1aaa
0c22e2  jmpr cc_C,0x0c235e
0c22e4  movb RL5,0xe254
0c22e8  cmpb RL5,0x1aa8
0c22ec  jmpr cc_ULE,0x0c235e
0c22ee  mov r4,0xcdfa
0c22f2  cmp r4,0x1aa6
0c22f6  jmpr cc_NC,0x0c235e
0c22f8  movb RL4,0xe30e
0c22fc  cmpb RL4,0x1aab
0c2300  jmpr cc_C,0x0c235e
0c2302  movb RL3,0xe20c
0c2306  cmpb RL3,#0x0
0c2308  jmpr cc_NE,0x0c235e
0c230a  jnb 0xfd46.0xf,0x0c235e
0c230e  bset 0xfd46.0xe
0c2310  mov r6,#0xe20d
0c2314  movbz r4,0xf429
0c2318  add r6,r4
0c231a  movb RL4,[r6]
0c231c  cmpb RL4,#0x0
0c231e  jmpr cc_EQ,0x0c2326
0c2320  movb RL4,[r6]
0c2322  subb RL4,#0x1
0c2324  movb [r6],RL4
0c2326  LAB_0c2326: movb RL4,[r6]
0c2328  cmpb RL4,#0x0
0c232a  jmpr cc_NE,0x0c236c
0c232c  movb [r6],0x1aa4
0c2330  movbz r4,0xf429
0c2334  shl r4,#0x1
0c2336  mov r12,[r4+#0xce04]
0c233a  mov r13,0x1aa0
0c233e  calls 0x098ffa
0c2342  mov r9,r4
0c2344  cmp r9,#0x0
0c2346  jmpr cc_SGE,0x0c2350
0c2348  jmpr cc_UC,0x0c234a
0c234a  LAB_0c234a: mov r4,r9
0c234c  neg r4
0c234e  jmpr cc_UC,0x0c2352
0c2350  LAB_0c2350: mov r4,r9
0c2352  LAB_0c2352: cmp r4,0x1aac
0c2356  jmpr cc_ULE,0x0c236c
0c2358  mov 0xcdf8,r9
0c235c  jmpr cc_UC,0x0c236c
0c235e  LAB_0c235e: bclr 0xfd46.0xe
0c2360  movb RL4,0x1aa4
0c2364  movbz r5,0xf429
0c2368  movb [r5+#0xe20d],RL4
0c236c  LAB_0c236c: mov r6,[r0+]
0c236e  mov r9,[r0+]
0c2370  ret
*/
