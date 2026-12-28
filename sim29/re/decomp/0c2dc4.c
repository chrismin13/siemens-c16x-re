// FUN_0c2dc4 @ 0c2dc4  (174 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0c2dc4(void)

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
       ((bVar2 = DAT_00e30e, DAT_001aab <= bVar2 && (cVar1 = DAT_00e225, cVar1 == '\0')))))) &&
     (uVar4 = DAT_00fd48, (uVar4 & 1) != 0)) {
    uVar4 = DAT_00fd46;
    DAT_00fd46 = uVar4 | 0x4000;
    uVar4 = (short)&UNK_00e20d + (ushort)DAT_00f429;
    if (*(char *)(uint3)uVar4 != '\0') {
      *(char *)(uint3)uVar4 = *(char *)(uint3)uVar4 + -1;
    }
    if (*(char *)(uint3)uVar4 == '\0') {
      *(undefined1 *)(uint3)uVar4 = DAT_001aa5;
      uVar3 = FUN_098ffa(*(undefined2 *)(uint3)((short)&DAT_00ce04 + (ushort)DAT_00f429 * 2),
                         _DAT_001aa2);
      uVar4 = uVar3;
      if ((short)uVar3 < 0) {
        uVar4 = -uVar3;
      }
      if (_DAT_001aae < uVar4) {
        DAT_00cdf8 = uVar3;
      }
    }
  }
  else {
    uVar4 = DAT_00fd46;
    DAT_00fd46 = uVar4 & 0xbfff;
    *(undefined1 *)(uint3)((short)&UNK_00e20d + (ushort)DAT_00f429) = DAT_001aa5;
  }
  return;
}


/* ---- disassembly ----
0c2dc4  mov [-r0],r9
0c2dc6  mov [-r0],r6
0c2dc8  mov 0xcdf8,0xff1c
0c2dcc  jb 0xfd0e.0xd,0x0c2e5e
0c2dd0  jb 0xfd46.0x7,0x0c2e5e
0c2dd4  movb RL4,0xe2c0
0c2dd8  cmpb RL4,0x1aa9
0c2ddc  jmpr cc_UGT,0x0c2e5e
0c2dde  cmpb RL4,0x1aaa
0c2de2  jmpr cc_C,0x0c2e5e
0c2de4  movb RL5,0xe254
0c2de8  cmpb RL5,0x1aa8
0c2dec  jmpr cc_ULE,0x0c2e5e
0c2dee  mov r4,0xcdfa
0c2df2  cmp r4,0x1aa6
0c2df6  jmpr cc_NC,0x0c2e5e
0c2df8  movb RL4,0xe30e
0c2dfc  cmpb RL4,0x1aab
0c2e00  jmpr cc_C,0x0c2e5e
0c2e02  movb RL3,0xe225
0c2e06  cmpb RL3,#0x0
0c2e08  jmpr cc_NE,0x0c2e5e
0c2e0a  jnb 0xfd48.0x0,0x0c2e5e
0c2e0e  bset 0xfd46.0xe
0c2e10  mov r6,#0xe20d
0c2e14  movbz r4,0xf429
0c2e18  add r6,r4
0c2e1a  movb RL4,[r6]
0c2e1c  cmpb RL4,#0x0
0c2e1e  jmpr cc_EQ,0x0c2e26
0c2e20  movb RL4,[r6]
0c2e22  subb RL4,#0x1
0c2e24  movb [r6],RL4
0c2e26  LAB_0c2e26: movb RL4,[r6]
0c2e28  cmpb RL4,#0x0
0c2e2a  jmpr cc_NE,0x0c2e6c
0c2e2c  movb [r6],0x1aa5
0c2e30  movbz r4,0xf429
0c2e34  shl r4,#0x1
0c2e36  mov r12,[r4+#0xce04]
0c2e3a  mov r13,0x1aa2
0c2e3e  calls 0x098ffa
0c2e42  mov r9,r4
0c2e44  cmp r9,#0x0
0c2e46  jmpr cc_SGE,0x0c2e50
0c2e48  jmpr cc_UC,0x0c2e4a
0c2e4a  LAB_0c2e4a: mov r4,r9
0c2e4c  neg r4
0c2e4e  jmpr cc_UC,0x0c2e52
0c2e50  LAB_0c2e50: mov r4,r9
0c2e52  LAB_0c2e52: cmp r4,0x1aae
0c2e56  jmpr cc_ULE,0x0c2e6c
0c2e58  mov 0xcdf8,r9
0c2e5c  jmpr cc_UC,0x0c2e6c
0c2e5e  LAB_0c2e5e: bclr 0xfd46.0xe
0c2e60  movb RL4,0x1aa5
0c2e64  movbz r5,0xf429
0c2e68  movb [r5+#0xe20d],RL4
0c2e6c  LAB_0c2e6c: mov r6,[r0+]
0c2e6e  mov r9,[r0+]
0c2e70  ret
*/
