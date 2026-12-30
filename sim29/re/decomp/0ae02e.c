// obd_fault_kl15_init @ 0ae02e  (606 bytes)

/* Boot & KL15 init (called by 0b0332): clears transient fault flags & backs off selected debounce
   counters across 0x92316[0..126] */

void obd_fault_kl15_init(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  ushort uVar5;
  
  uVar5 = 0;
  do {
    uVar3 = uVar5 * 10;
    if (((*(ushort *)((uint3)uVar3 + 0x9231e) & 0x100) != 0) &&
       ((*(ushort *)((uint3)uVar3 + 0x9231e) & 0x200) != 0)) {
      uVar2 = uVar3 + 0x631c;
      uVar1 = *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfeff;
      *(undefined1 *)
       ((uint3)(*(short *)((uint3)(uVar2 & 0x3fff) + 0xf0000) + 3U & 0x3fff) + 0xf0000) = 0;
      uVar1 = *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfff0;
    }
    uVar1 = *(ushort *)((uint3)(uVar3 + 0x631c & 0x3fff) + 0xf0000);
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfdff;
    uVar3 = *(ushort *)((uint3)(uVar3 + 0x631c & 0x3fff) + 0xf0000);
    *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0xfbff;
    uVar5 = uVar5 + 1;
  } while (uVar5 < 0x7f);
  if ((DAT_09262a & 0x300) == 0x200) {
    if ((*(ushort *)((uint3)(DAT_092628 & 0x3fff) + 0xf0000) & 0x100) == 0) {
      DAT_00c589 = 0;
    }
    else {
      *(ushort *)((uint3)(DAT_092628 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_092628 & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1782,DAT_0f172c);
      DAT_00c589 = uVar4;
    }
  }
  if ((DAT_092634 & 0x300) == 0x200) {
    if ((*(ushort *)((uint3)(DAT_092632 & 0x3fff) + 0xf0000) & 0x100) == 0) {
      DAT_00c58d = 0;
    }
    else {
      *(ushort *)((uint3)(DAT_092632 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_092632 & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1783,DAT_0f172d);
      DAT_00c58d = uVar4;
    }
  }
  if ((DAT_09263e & 0x300) == 0x200) {
    if ((*(ushort *)((uint3)(DAT_09263c & 0x3fff) + 0xf0000) & 0x100) == 0) {
      DAT_00c591 = 0;
    }
    else {
      *(ushort *)((uint3)(DAT_09263c & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_09263c & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1785,DAT_0f172f);
      DAT_00c591 = uVar4;
    }
  }
  if ((DAT_092648 & 0x300) == 0x200) {
    if ((*(ushort *)((uint3)(DAT_092646 & 0x3fff) + 0xf0000) & 0x100) == 0) {
      DAT_00c595 = 0;
    }
    else {
      *(ushort *)((uint3)(DAT_092646 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_092646 & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1786,DAT_0f1730);
      DAT_00c595 = uVar4;
    }
  }
  if ((DAT_092652 & 0x300) == 0x200) {
    if ((*(ushort *)((uint3)(DAT_092650 & 0x3fff) + 0xf0000) & 0x100) == 0) {
      DAT_00c599 = 0;
    }
    else {
      *(ushort *)((uint3)(DAT_092650 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_092650 & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1784,DAT_0f172e);
      DAT_00c599 = uVar4;
    }
  }
  if ((DAT_09265c & 0x300) == 0x200) {
    if ((*(ushort *)((uint3)(DAT_09265a & 0x3fff) + 0xf0000) & 0x100) == 0) {
      DAT_00c59d = 0;
    }
    else {
      *(ushort *)((uint3)(DAT_09265a & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_09265a & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f177f,DAT_0f1729);
      DAT_00c59d = uVar4;
    }
  }
  if ((DAT_0924cc & 0x300) == 0x200) {
    if ((*(ushort *)((uint3)(DAT_0924ca & 0x3fff) + 0xf0000) & 0x100) == 0) {
      DAT_00c4fd = 0;
    }
    else {
      *(ushort *)((uint3)(DAT_0924ca & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_0924ca & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f178f,DAT_0f1739);
      DAT_00c4fd = uVar4;
    }
  }
  if ((DAT_0924e0 & 0x300) == 0x200) {
    if ((*(ushort *)((uint3)(DAT_0924de & 0x3fff) + 0xf0000) & 0x100) == 0) {
      DAT_00c505 = 0;
    }
    else {
      *(ushort *)((uint3)(DAT_0924de & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_0924de & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1791,DAT_0f173b);
      DAT_00c505 = uVar4;
    }
  }
  if ((DAT_0924d6 & 0x300) == 0x200) {
    if ((*(ushort *)((uint3)(DAT_0924d4 & 0x3fff) + 0xf0000) & 0x100) == 0) {
      DAT_00c501 = 0;
    }
    else {
      *(ushort *)((uint3)(DAT_0924d4 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_0924d4 & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1790,DAT_0f173a);
      DAT_00c501 = uVar4;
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
