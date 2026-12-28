// FUN_0b3230 @ 0b3230  (142 bytes)

void FUN_0b3230(void)

{
  char *pcVar1;
  byte bVar2;
  byte bVar3;
  undefined1 uVar4;
  ushort uVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  short sVar8;
  char cVar9;
  byte bVar10;
  
  uVar5 = DAT_00fd5a;
  if (((uVar5 & 0x100) == 0) && (DAT_00226b == '\0')) {
    DAT_00e15a = 0xff;
  }
  else {
    cVar9 = '\x7f';
    bVar10 = 0;
    do {
      pcVar1 = (char *)((short)&DAT_00e1fa + (ushort)bVar10);
      if (*pcVar1 <= cVar9) {
        cVar9 = *(char *)ZEXT23(pcVar1);
      }
      bVar10 = bVar10 + 1;
    } while (bVar10 < 4);
    uVar4 = DAT_00e174;
    uVar6 = DAT_00e171;
    uVar7 = FUN_098ffa(uVar4,uVar6);
    sVar8 = FUN_09904a(uVar7,(short)cVar9);
    if (sVar8 < 0x100) {
      if (sVar8 < 0) {
        uVar6 = 0;
      }
      else {
        uVar6 = (undefined1)sVar8;
      }
    }
    else {
      uVar6 = 0xff;
    }
    DAT_00e15b = uVar6;
    bVar3 = DAT_00e16d;
    bVar10 = DAT_00e15b;
    bVar2 = DAT_00e15b;
    if (bVar3 == bVar2 || bVar3 < bVar10) {
      uVar6 = DAT_00e15b;
    }
    else {
      uVar6 = DAT_00e16d;
    }
    DAT_00e15a = uVar6;
  }
  return;
}


/* ---- disassembly ----
0b3230  mov [-r0],r9
0b3232  mov [-r0],r7
0b3234  mov [-r0],r6
0b3236  jb 0xfd5a.0x8,0x0b3242
0b323a  movb RL4,0x226b
0b323e  cmpb RL4,#0x0
0b3240  jmpr cc_EQ,0x0b32b2
0b3242  LAB_0b3242: movb RL6,#0x7f
0b3246  movb RL7,#0x0
0b3248  LAB_0b3248: mov r1,#0xe1fa
0b324c  movbz r4,RL7
0b324e  add r1,r4
0b3250  cmpb RL6,[r1]
0b3252  jmpr cc_SGE,0x0b3258
0b3254  jmpr cc_UC,0x0b3256
0b3256  LAB_0b3256: jmpr cc_UC,0x0b325a
0b3258  LAB_0b3258: movb RL6,[r1]
0b325a  LAB_0b325a: addb RL7,#0x1
0b325c  cmpb RL7,#0x4
0b325e  jmpr cc_C,0x0b3248
0b3260  movbz r12,0xe174
0b3264  movbz r13,0xe171
0b3268  calls 0x098ffa
0b326c  mov r9,r4
0b326e  mov r12,r9
0b3270  movbs r13,RL6
0b3272  calls 0x09904a
0b3276  mov r9,r4
0b3278  cmp r9,#0xff
0b327c  jmpr cc_SLE,0x0b3286
0b327e  jmpr cc_UC,0x0b3280
0b3280  LAB_0b3280: mov r4,#0xff
0b3284  jmpr cc_UC,0x0b3292
0b3286  LAB_0b3286: cmp r9,#0x0
0b3288  jmpr cc_SGE,0x0b3290
0b328a  jmpr cc_UC,0x0b328c
0b328c  LAB_0b328c: mov r4,#0x0
0b328e  jmpr cc_UC,0x0b3292
0b3290  LAB_0b3290: mov r4,r9
0b3292  LAB_0b3292: movb 0xe15b,RL4
0b3296  movb RL5,0xe16d
0b329a  cmpb RL5,0xe15b
0b329e  jmpr cc_ULE,0x0b32a8
0b32a0  jmpr cc_UC,0x0b32a2
0b32a2  LAB_0b32a2: movb RL4,0xe16d
0b32a6  jmpr cc_UC,0x0b32ac
0b32a8  LAB_0b32a8: movb RL4,0xe15b
0b32ac  LAB_0b32ac: movb 0xe15a,RL4
0b32b0  jmpr cc_UC,0x0b32b6
0b32b2  LAB_0b32b2: movb 0xe15a,0xff1e
0b32b6  LAB_0b32b6: mov r6,[r0+]
0b32b8  mov r7,[r0+]
0b32ba  mov r9,[r0+]
0b32bc  rets
*/
