// FUN_0ae02e @ 0ae02e  (606 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0ae02e(void)

{
  ushort uVar1;
  short sVar2;
  undefined1 uVar3;
  ushort uVar4;
  
  uVar4 = 0;
  do {
    sVar2 = uVar4 * 10;
    if (((*(ushort *)(uint3)(sVar2 + 0x631e) & 0x100) != 0) &&
       ((*(ushort *)(uint3)(sVar2 + 0x631e) & 0x200) != 0)) {
      uVar1 = sVar2 + 0x631c;
      *(ushort *)(uint3)*(ushort *)(uint3)uVar1 = *(ushort *)(uint3)*(ushort *)(uint3)uVar1 & 0xfeff
      ;
      *(undefined1 *)(uint3)(*(short *)(uint3)uVar1 + 3) = 0;
      *(ushort *)(uint3)*(ushort *)(uint3)uVar1 = *(ushort *)(uint3)*(ushort *)(uint3)uVar1 & 0xfff0
      ;
    }
    uVar1 = *(ushort *)(uint3)(sVar2 + 0x631cU);
    *(ushort *)(uint3)uVar1 = *(ushort *)(uint3)uVar1 & 0xfdff;
    uVar1 = *(ushort *)(uint3)(sVar2 + 0x631cU);
    *(ushort *)(uint3)uVar1 = *(ushort *)(uint3)uVar1 & 0xfbff;
    uVar4 = uVar4 + 1;
  } while (uVar4 < 0x7f);
  if ((_DAT_00662a & 0x300) == 0x200) {
    if ((*(ushort *)(uint3)_DAT_006628 & 0x100) == 0) {
      DAT_00c589 = 0;
    }
    else {
      *(ushort *)(uint3)_DAT_006628 = *(ushort *)(uint3)_DAT_006628 & 0xfeff;
      uVar3 = FUN_099064(DAT_001782,DAT_00172c);
      DAT_00c589 = uVar3;
    }
  }
  if ((_DAT_006634 & 0x300) == 0x200) {
    if ((*(ushort *)(uint3)_DAT_006632 & 0x100) == 0) {
      DAT_00c58d = 0;
    }
    else {
      *(ushort *)(uint3)_DAT_006632 = *(ushort *)(uint3)_DAT_006632 & 0xfeff;
      uVar3 = FUN_099064(DAT_001783,DAT_00172d);
      DAT_00c58d = uVar3;
    }
  }
  if ((_DAT_00663e & 0x300) == 0x200) {
    if ((*(ushort *)(uint3)_DAT_00663c & 0x100) == 0) {
      DAT_00c591 = 0;
    }
    else {
      *(ushort *)(uint3)_DAT_00663c = *(ushort *)(uint3)_DAT_00663c & 0xfeff;
      uVar3 = FUN_099064(DAT_001785,DAT_00172f);
      DAT_00c591 = uVar3;
    }
  }
  if ((_DAT_006648 & 0x300) == 0x200) {
    if ((*(ushort *)(uint3)_DAT_006646 & 0x100) == 0) {
      DAT_00c595 = 0;
    }
    else {
      *(ushort *)(uint3)_DAT_006646 = *(ushort *)(uint3)_DAT_006646 & 0xfeff;
      uVar3 = FUN_099064(DAT_001786,DAT_001730);
      DAT_00c595 = uVar3;
    }
  }
  if ((_DAT_006652 & 0x300) == 0x200) {
    if ((*(ushort *)(uint3)_DAT_006650 & 0x100) == 0) {
      DAT_00c599 = 0;
    }
    else {
      *(ushort *)(uint3)_DAT_006650 = *(ushort *)(uint3)_DAT_006650 & 0xfeff;
      uVar3 = FUN_099064(DAT_001784,DAT_00172e);
      DAT_00c599 = uVar3;
    }
  }
  if ((_DAT_00665c & 0x300) == 0x200) {
    if ((*(ushort *)(uint3)_DAT_00665a & 0x100) == 0) {
      DAT_00c59d = 0;
    }
    else {
      *(ushort *)(uint3)_DAT_00665a = *(ushort *)(uint3)_DAT_00665a & 0xfeff;
      uVar3 = FUN_099064(DAT_00177f,DAT_001729);
      DAT_00c59d = uVar3;
    }
  }
  if ((_DAT_0064cc & 0x300) == 0x200) {
    if ((*(ushort *)(uint3)_DAT_0064ca & 0x100) == 0) {
      DAT_00c4fd = 0;
    }
    else {
      *(ushort *)(uint3)_DAT_0064ca = *(ushort *)(uint3)_DAT_0064ca & 0xfeff;
      uVar3 = FUN_099064(DAT_00178f,DAT_001739);
      DAT_00c4fd = uVar3;
    }
  }
  if ((_DAT_0064e0 & 0x300) == 0x200) {
    if ((*(ushort *)(uint3)_DAT_0064de & 0x100) == 0) {
      DAT_00c505 = 0;
    }
    else {
      *(ushort *)(uint3)_DAT_0064de = *(ushort *)(uint3)_DAT_0064de & 0xfeff;
      uVar3 = FUN_099064(DAT_001791,DAT_00173b);
      DAT_00c505 = uVar3;
    }
  }
  if ((_DAT_0064d6 & 0x300) == 0x200) {
    if ((*(ushort *)(uint3)_DAT_0064d4 & 0x100) == 0) {
      DAT_00c501 = 0;
    }
    else {
      *(ushort *)(uint3)_DAT_0064d4 = *(ushort *)(uint3)_DAT_0064d4 & 0xfeff;
      uVar3 = FUN_099064(DAT_001790,DAT_00173a);
      DAT_00c501 = uVar3;
    }
  }
  return;
}


/* ---- disassembly ----
0ae02e  mov [-r0],r9
0ae030  mov [-r0],r8
0ae032  mov [-r0],r7
0ae034  mov [-r0],r6
0ae036  mov r9,#0x0
0ae038  LAB_0ae038: mov r6,r9
0ae03a  shl r6,#0x2
0ae03c  add r6,r9
0ae03e  shl r6,#0x1
0ae040  mov r8,[r6+#0x631e]
0ae044  mov r4,#0x100
0ae048  and r4,r8
0ae04a  cmp r4,#0x0
0ae04c  jmpr cc_EQ,0x0ae07a
0ae04e  mov r4,#0x200
0ae052  and r4,r8
0ae054  cmp r4,#0x0
0ae056  jmpr cc_EQ,0x0ae07a
0ae058  mov r7,#0x631c
0ae05c  add r7,r6
0ae05e  mov r4,[r7]
0ae060  mov r5,[r4]
0ae062  and r5,#0xfeff
0ae066  mov [r4],r5
0ae068  movb RL4,#0x0
0ae06a  mov r5,[r7]
0ae06c  movb [r5+#0x3],RL4
0ae070  mov r4,[r7]
0ae072  mov r5,[r4]
0ae074  and r5,#0xfff0
0ae078  mov [r4],r5
0ae07a  LAB_0ae07a: mov r7,#0x631c
0ae07e  add r7,r6
0ae080  mov r4,[r7]
0ae082  mov r5,[r4]
0ae084  and r5,#0xfdff
0ae088  mov [r4],r5
0ae08a  mov r4,[r7]
0ae08c  mov r5,[r4]
0ae08e  and r5,#0xfbff
0ae092  mov [r4],r5
0ae094  add r9,#0x1
0ae096  cmp r9,#0x7f
0ae09a  jmpr cc_C,0x0ae038
0ae09c  mov r4,0x662a
0ae0a0  and r4,#0x300
0ae0a4  cmp r4,#0x200
0ae0a8  jmpr cc_NE,0x0ae0d2
0ae0aa  mov r4,0x6628
0ae0ae  mov r5,[r4]
0ae0b0  jnb r5.0x8,0x0ae0ce
0ae0b4  mov r5,[r4]
0ae0b6  and r5,#0xfeff
0ae0ba  mov [r4],r5
0ae0bc  movbz r12,0x1782
0ae0c0  movbz r13,0x172c
0ae0c4  calls 0x099064
0ae0c8  movb 0xc589,RL4
0ae0cc  jmpr cc_UC,0x0ae0d2
0ae0ce  LAB_0ae0ce: movb 0xc589,0xff1c
0ae0d2  LAB_0ae0d2: mov r4,0x6634
0ae0d6  and r4,#0x300
0ae0da  cmp r4,#0x200
0ae0de  jmpr cc_NE,0x0ae108
0ae0e0  mov r4,0x6632
0ae0e4  mov r5,[r4]
0ae0e6  jnb r5.0x8,0x0ae104
0ae0ea  mov r5,[r4]
0ae0ec  and r5,#0xfeff
0ae0f0  mov [r4],r5
0ae0f2  movbz r12,0x1783
0ae0f6  movbz r13,0x172d
0ae0fa  calls 0x099064
0ae0fe  movb 0xc58d,RL4
0ae102  jmpr cc_UC,0x0ae108
0ae104  LAB_0ae104: movb 0xc58d,0xff1c
0ae108  LAB_0ae108: mov r4,0x663e
0ae10c  and r4,#0x300
0ae110  cmp r4,#0x200
0ae114  jmpr cc_NE,0x0ae13e
0ae116  mov r4,0x663c
0ae11a  mov r5,[r4]
0ae11c  jnb r5.0x8,0x0ae13a
0ae120  mov r5,[r4]
0ae122  and r5,#0xfeff
0ae126  mov [r4],r5
0ae128  movbz r12,0x1785
0ae12c  movbz r13,0x172f
0ae130  calls 0x099064
0ae134  movb 0xc591,RL4
0ae138  jmpr cc_UC,0x0ae13e
0ae13a  LAB_0ae13a: movb 0xc591,0xff1c
0ae13e  LAB_0ae13e: mov r4,0x6648
0ae142  and r4,#0x300
0ae146  cmp r4,#0x200
0ae14a  jmpr cc_NE,0x0ae174
0ae14c  mov r4,0x6646
0ae150  mov r5,[r4]
0ae152  jnb r5.0x8,0x0ae170
0ae156  mov r5,[r4]
0ae158  and r5,#0xfeff
0ae15c  mov [r4],r5
0ae15e  movbz r12,0x1786
0ae162  movbz r13,0x1730
0ae166  calls 0x099064
0ae16a  movb 0xc595,RL4
0ae16e  jmpr cc_UC,0x0ae174
0ae170  LAB_0ae170: movb 0xc595,0xff1c
0ae174  LAB_0ae174: mov r4,0x6652
0ae178  and r4,#0x300
0ae17c  cmp r4,#0x200
0ae180  jmpr cc_NE,0x0ae1aa
0ae182  mov r4,0x6650
0ae186  mov r5,[r4]
0ae188  jnb r5.0x8,0x0ae1a6
0ae18c  mov r5,[r4]
0ae18e  and r5,#0xfeff
0ae192  mov [r4],r5
0ae194  movbz r12,0x1784
0ae198  movbz r13,0x172e
0ae19c  calls 0x099064
0ae1a0  movb 0xc599,RL4
0ae1a4  jmpr cc_UC,0x0ae1aa
0ae1a6  LAB_0ae1a6: movb 0xc599,0xff1c
0ae1aa  LAB_0ae1aa: mov r4,0x665c
0ae1ae  and r4,#0x300
0ae1b2  cmp r4,#0x200
0ae1b6  jmpr cc_NE,0x0ae1e0
0ae1b8  mov r4,0x665a
0ae1bc  mov r5,[r4]
0ae1be  jnb r5.0x8,0x0ae1dc
0ae1c2  mov r5,[r4]
0ae1c4  and r5,#0xfeff
0ae1c8  mov [r4],r5
0ae1ca  movbz r12,0x177f
0ae1ce  movbz r13,0x1729
0ae1d2  calls 0x099064
0ae1d6  movb 0xc59d,RL4
0ae1da  jmpr cc_UC,0x0ae1e0
0ae1dc  LAB_0ae1dc: movb 0xc59d,0xff1c
0ae1e0  LAB_0ae1e0: mov r4,0x64cc
0ae1e4  and r4,#0x300
0ae1e8  cmp r4,#0x200
0ae1ec  jmpr cc_NE,0x0ae216
0ae1ee  mov r4,0x64ca
0ae1f2  mov r5,[r4]
0ae1f4  jnb r5.0x8,0x0ae212
0ae1f8  mov r5,[r4]
0ae1fa  and r5,#0xfeff
0ae1fe  mov [r4],r5
0ae200  movbz r12,0x178f
0ae204  movbz r13,0x1739
0ae208  calls 0x099064
0ae20c  movb 0xc4fd,RL4
0ae210  jmpr cc_UC,0x0ae216
0ae212  LAB_0ae212: movb 0xc4fd,0xff1c
0ae216  LAB_0ae216: mov r4,0x64e0
0ae21a  and r4,#0x300
0ae21e  cmp r4,#0x200
0ae222  jmpr cc_NE,0x0ae24c
0ae224  mov r4,0x64de
0ae228  mov r5,[r4]
0ae22a  jnb r5.0x8,0x0ae248
0ae22e  mov r5,[r4]
0ae230  and r5,#0xfeff
0ae234  mov [r4],r5
0ae236  movbz r12,0x1791
0ae23a  movbz r13,0x173b
0ae23e  calls 0x099064
0ae242  movb 0xc505,RL4
0ae246  jmpr cc_UC,0x0ae24c
0ae248  LAB_0ae248: movb 0xc505,0xff1c
0ae24c  LAB_0ae24c: mov r4,0x64d6
0ae250  and r4,#0x300
0ae254  cmp r4,#0x200
0ae258  jmpr cc_NE,0x0ae282
0ae25a  mov r4,0x64d4
0ae25e  mov r5,[r4]
0ae260  jnb r5.0x8,0x0ae27e
0ae264  mov r5,[r4]
0ae266  and r5,#0xfeff
0ae26a  mov [r4],r5
0ae26c  movbz r12,0x1790
0ae270  movbz r13,0x173a
0ae274  calls 0x099064
0ae278  movb 0xc501,RL4
0ae27c  jmpr cc_UC,0x0ae282
0ae27e  LAB_0ae27e: movb 0xc501,0xff1c
0ae282  LAB_0ae282: mov r6,[r0+]
0ae284  mov r7,[r0+]
0ae286  mov r8,[r0+]
0ae288  mov r9,[r0+]
0ae28a  rets
*/
