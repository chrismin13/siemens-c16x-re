// FUN_0c7110 @ 0c7110  (356 bytes)

/* WARNING: Removing unreachable block (ram,0x0c7140) */
/* WARNING: Removing unreachable block (ram,0x0c744c) */

void FUN_0c7110(void)

{
  ushort uVar1;
  char cVar2;
  short sVar3;
  byte bVar4;
  
  DAT_00d008 = 0xce28;
  cVar2 = DAT_00cf55;
  if (cVar2 != -1) {
    cVar2 = DAT_00cf55;
    DAT_00cf55 = cVar2 + '\x01';
  }
  uVar1 = DAT_00fd4c;
  if ((uVar1 & 0x20) == 0) {
    bVar4 = DAT_00e382;
    if (DAT_002159 < bVar4) {
      sVar3 = DAT_00d008;
      *(undefined2 *)(uint3)(sVar3 + 0x12a) = 5;
    }
    else {
      sVar3 = DAT_00d008;
      if (*(ushort *)(uint3)(sVar3 + 0x12a) < 6) {
                    /* WARNING: Could not emulate address calculation at 0x0c7180 */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((uint3)*(ushort *)(*(ushort *)(uint3)(sVar3 + 0x12a) * 2 + 0x7406 & 0x3fff) |
                  0xc0000))();
        return;
      }
      sVar3 = DAT_00d008;
      *(undefined2 *)(uint3)(sVar3 + 0x12a) = 2;
    }
  }
  else {
    sVar3 = DAT_00d008;
    *(undefined2 *)(uint3)(sVar3 + 0x12a) = 0;
  }
  sVar3 = DAT_00d008;
  if (*(ushort *)(uint3)(sVar3 + 0x12a) < 6) {
                    /* WARNING: Could not emulate address calculation at 0x0c72a6 */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)(*(ushort *)(uint3)(sVar3 + 0x12a) * 2 + 0x7412 & 0x3fff) | 0xc0000
              ))();
    return;
  }
  sVar3 = DAT_00d008;
  *(undefined2 *)(uint3)(sVar3 + 0x12a) = 2;
  sVar3 = DAT_00d008;
  uVar1 = sVar3 + 0x130;
  if (*(char *)(uint3)uVar1 == '\0') {
    sVar3 = DAT_00d008;
    if (DAT_0020f8 < *(byte *)(uint3)(sVar3 + 0x12e)) {
      uVar1 = sVar3 + 0x12f;
      if (*(byte *)(uint3)uVar1 < DAT_001e8e) {
        cVar2 = DAT_00e251;
        if (cVar2 == '\0') {
          *(char *)(uint3)uVar1 = *(char *)(uint3)uVar1 + '\x01';
        }
      }
      else {
        cVar2 = DAT_00e251;
        if (cVar2 == '\0') {
          sVar3 = DAT_00d008;
          *(char *)(uint3)(sVar3 + 0x130U) = *(char *)(uint3)(sVar3 + 0x130U) + '\x01';
        }
        sVar3 = DAT_00d008;
        *(undefined1 *)(uint3)(sVar3 + 0x12f) = 0;
        sVar3 = DAT_00d008;
        *(byte *)(uint3)(sVar3 + 0x12e) = DAT_0020f4;
      }
    }
    else {
      sVar3 = DAT_00d008;
      *(undefined1 *)(uint3)(sVar3 + 0x12f) = 0;
    }
  }
  else if (*(byte *)(uint3)uVar1 < DAT_001e8c) {
    cVar2 = DAT_00e251;
    if (cVar2 == '\0') {
      *(char *)(uint3)uVar1 = *(char *)(uint3)uVar1 + '\x01';
    }
    sVar3 = DAT_00d008;
    uVar1 = sVar3 + 0x12e;
    bVar4 = DAT_0020f4;
    if (*(byte *)(uint3)uVar1 < DAT_0020f4) {
      bVar4 = *(byte *)(uint3)uVar1;
    }
    *(byte *)(uint3)uVar1 = bVar4;
  }
  else {
    sVar3 = DAT_00d008;
    *(undefined1 *)(uint3)(sVar3 + 0x130) = 0;
  }
  return;
}


/* ---- disassembly ----
0c7110  mov [-r0],r9
0c7112  mov [-r0],r8
0c7114  mov [-r0],r7
0c7116  mov [-r0],r6
0c7118  movb RL7,#0x0
0c711a  LAB_0c711a: mov r4,#0xce28
0c711e  mov 0xd008,r4
0c7122  mov r8,0xd260
0c7126  bmov r9.0x0,0xfd74.0x1
0c712a  mov r1,r4
0c712c  add r1,#0x12d
0c7130  movb RL4,[r1]
0c7132  cmpb RL4,#0xff
0c7136  jmpr cc_NC,0x0c713e
0c7138  movb RL4,[r1]
0c713a  addb RL4,#0x1
0c713c  movb [r1],RL4
0c713e  LAB_0c713e: cmpb RL7,#0x0
0c7140  jmpr cc_NE,0x0c7154
0c7142  jnb 0xfd4c.0x5,0x0c7154
0c7146  mov r4,#0x0
0c7148  mov r5,0xd008
0c714c  mov [r5+#0x12a],r4
0c7150  jmpa cc_UC,0x0c7292
0c7154  LAB_0c7154: movb RL4,0xe382
0c7158  cmpb RL4,0x2159
0c715c  jmpr cc_ULE,0x0c716c
0c715e  mov r4,#0x5
0c7160  mov r5,0xd008
0c7164  mov [r5+#0x12a],r4
0c7168  jmpa cc_UC,0x0c7292
0c716c  LAB_0c716c: mov r4,0xd008
0c7170  mov r5,[r4+#0x12a]
0c7174  cmp r5,#0x5
0c7176  jmpa cc_UGT,0x0c7288
0c717a  shl r5,#0x1
0c717c  add r5,#0x7406
0c7180  mov r5,[r5]
0c7182  jmpi cc_UC,[r5]
0c7288  LAB_0c7288: mov r4,#0x2
0c728a  mov r5,0xd008
0c728e  mov [r5+#0x12a],r4
0c7292  LAB_0c7292: mov r4,0xd008
0c7296  mov r5,[r4+#0x12a]
0c729a  cmp r5,#0x5
0c729c  jmpa cc_UGT,0x0c738c
0c72a0  shl r5,#0x1
0c72a2  add r5,#0x7412
0c72a6  mov r5,[r5]
0c72a8  jmpi cc_UC,[r5]
0c738c  LAB_0c738c: mov r4,#0x2
0c738e  mov r5,0xd008
0c7392  mov [r5+#0x12a],r4
0c7396  mov r1,0xd008
0c739a  add r1,#0x130
0c739e  movb RL4,[r1]
0c73a0  cmpb RL4,#0x0
0c73a2  jmpr cc_EQ,0x0c73e4
0c73a4  movb RL4,[r1]
0c73a6  cmpb RL4,0x1e8c
0c73aa  jmpr cc_NC,0x0c73d8
0c73ac  movb RL4,0xe251
0c73b0  cmpb RL4,#0x0
0c73b2  jmpr cc_NE,0x0c73ba
0c73b4  movb RL5,[r1]
0c73b6  addb RL5,#0x1
0c73b8  movb [r1],RL5
0c73ba  LAB_0c73ba: mov r1,0xd008
0c73be  add r1,#0x12e
0c73c2  movb RL4,[r1]
0c73c4  cmpb RL4,0x20f4
0c73c8  jmpr cc_NC,0x0c73d0
0c73ca  jmpr cc_UC,0x0c73cc
0c73cc  LAB_0c73cc: movb RL4,[r1]
0c73ce  jmpr cc_UC,0x0c73d4
0c73d0  LAB_0c73d0: movb RL4,0x20f4
0c73d4  LAB_0c73d4: movb [r1],RL4
0c73d6  jmpr cc_UC,0x0c7448
0c73d8  LAB_0c73d8: movb RL4,#0x0
0c73da  mov r5,0xd008
0c73de  movb [r5+#0x130],RL4
0c73e2  jmpr cc_UC,0x0c7448
0c73e4  LAB_0c73e4: mov r4,0xd008
0c73e8  movb RL5,[r4+#0x12e]
0c73ec  cmpb RL5,0x20f8
0c73f0  jmpr cc_ULE,0x0c743e
0c73f2  mov r1,r4
0c73f4  add r1,#0x12f
0c73f8  movb RL4,[r1]
0c73fa  cmpb RL4,0x1e8e
0c73fe  jmpr cc_NC,0x0c7410
0c7400  movb RL4,0xe251
0c7404  cmpb RL4,#0x0
0c7406  jmpr cc_NE,0x0c7448
0c7408  movb RL5,[r1]
0c740a  addb RL5,#0x1
0c740c  movb [r1],RL5
0c740e  jmpr cc_UC,0x0c7448
0c7410  LAB_0c7410: movb RL4,0xe251
0c7414  cmpb RL4,#0x0
0c7416  jmpr cc_NE,0x0c7426
0c7418  mov r4,0xd008
0c741c  add r4,#0x130
0c7420  movb RL5,[r4]
0c7422  addb RL5,#0x1
0c7424  movb [r4],RL5
0c7426  LAB_0c7426: movb RL4,#0x0
0c7428  mov r5,0xd008
0c742c  movb [r5+#0x12f],RL4
0c7430  movb RL4,0x20f4
0c7434  mov r5,0xd008
0c7438  movb [r5+#0x12e],RL4
0c743c  jmpr cc_UC,0x0c7448
0c743e  LAB_0c743e: movb RL4,#0x0
0c7440  mov r5,0xd008
0c7444  movb [r5+#0x12f],RL4
0c7448  LAB_0c7448: addb RL7,#0x1
0c744a  cmpb RL7,#0x1
0c744c  jmpa cc_C,0x0c711a
0c7450  mov r6,[r0+]
0c7452  mov r7,[r0+]
0c7454  mov r8,[r0+]
0c7456  mov r9,[r0+]
0c7458  rets
*/
