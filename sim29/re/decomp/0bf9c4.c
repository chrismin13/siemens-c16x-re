// FUN_0bf9c4 @ 0bf9c4  (184 bytes)

void FUN_0bf9c4(undefined2 param_1,byte param_2,ushort param_3,ushort param_4)

{
  undefined2 uVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  byte bVar5;
  undefined1 uVar6;
  bool bVar7;
  char cVar8;
  
  bVar7 = false;
  DAT_00cdf4 = param_1;
  DAT_00e1ee = param_2;
  sVar2 = DAT_00cdf4;
  bVar5 = DAT_00e1ee;
  DAT_00cdf6 = sVar2 + (ushort)bVar5;
  DAT_00e1ef = 0;
  if (param_2 < 3) {
    bVar7 = true;
  }
  else {
    uVar3 = DAT_00cdf4;
    cVar8 = FUN_0bf942(*(undefined1 *)(uint3)uVar3,uVar3 + 1,param_2 - 1,param_1);
    if (cVar8 == '\x01') {
      bVar7 = true;
    }
    else if ((cVar8 == '\x02') &&
            ((uVar3 = DAT_00cdf4, *(char *)(uint3)uVar3 == '\x01' ||
             (*(char *)(uint3)uVar3 == '\x02')))) {
      uVar1 = DAT_00cdf0;
      uVar4 = DAT_00cdf4;
      uVar6 = DAT_00e1ee;
      FUN_0be0d2(uVar4,uVar6,(short)&DAT_00cdf6,(short)&DAT_00e1ef,uVar1);
    }
  }
  if (bVar7) {
    uVar3 = DAT_00cdf4;
    if ((byte)(*(char *)(uint3)uVar3 - 1U) < 9) {
                    /* WARNING: Could not emulate address calculation at 0x0bfa5e */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)
                         ((ushort)(byte)(*(char *)(uint3)uVar3 - 1U) * 2 + 0x71ce & 0x3fff) |
                0xb0000))();
      return;
    }
  }
  uVar1 = DAT_00cdf6;
  *(undefined2 *)(uint3)param_3 = uVar1;
  uVar6 = DAT_00e1ef;
  *(undefined1 *)(uint3)param_4 = uVar6;
  return;
}


/* ---- disassembly ----
0bf9c4  mov [-r0],r15
0bf9c6  mov [-r0],r14
0bf9c8  mov [-r0],r12
0bf9ca  mov [-r0],r7
0bf9cc  mov [-r0],r6
0bf9ce  mov r7,r13
0bf9d0  movb RL6,#0x0
0bf9d2  mov 0xcdf4,r12
0bf9d6  movb 0xe1ee,RL7
0bf9da  mov r4,0xcdf4
0bf9de  movbz r5,0xe1ee
0bf9e2  add r4,r5
0bf9e4  mov 0xcdf6,r4
0bf9e8  movb 0xe1ef,0xff1c
0bf9ec  cmpb RL7,#0x2
0bf9ee  jmpr cc_ULE,0x0bfa42
0bf9f0  mov r5,0xcdf4
0bf9f4  movb RL4,[r5]
0bf9f6  movbz r12,RL4
0bf9f8  mov r13,r5
0bf9fa  add r13,#0x1
0bf9fc  movb RL4,RL7
0bf9fe  subb RL4,#0x1
0bfa00  movbz r14,RL4
0bfa02  calls 0x0bf942
0bfa06  cmpb RL4,#0x1
0bfa08  jmpr cc_EQ,0x0bfa3e
0bfa0a  cmpb RL4,#0x2
0bfa0c  jmpr cc_EQ,0x0bfa10
0bfa0e  jmpr cc_UC,0x0bfa44
0bfa10  LAB_0bfa10: mov r4,0xcdf4
0bfa14  movb RL5,[r4]
0bfa16  cmpb RL5,#0x1
0bfa18  jmpr cc_EQ,0x0bfa20
0bfa1a  movb RL5,[r4]
0bfa1c  cmpb RL5,#0x2
0bfa1e  jmpr cc_NE,0x0bfa44
0bfa20  LAB_0bfa20: mov r4,0xcdf0
0bfa24  mov [-r0],r4
0bfa26  mov r12,0xcdf4
0bfa2a  movbz r13,0xe1ee
0bfa2e  mov r14,#0xcdf6
0bfa32  mov r15,#0xe1ef
0bfa36  calls 0x0be0d2
0bfa3a  add r0,#0x2
0bfa3c  jmpr cc_UC,0x0bfa44
0bfa3e  LAB_0bfa3e: movb RL6,#0x1
0bfa40  jmpr cc_UC,0x0bfa44
0bfa42  LAB_0bfa42: movb RL6,#0x1
0bfa44  LAB_0bfa44: cmpb RL6,#0x0
0bfa46  jmpr cc_EQ,0x0bfb02
0bfa48  mov r4,0xcdf4
0bfa4c  movb RL5,[r4]
0bfa4e  subb RL5,#0x1
0bfa50  cmpb RL5,#0x8
0bfa54  jmpr cc_UGT,0x0bfb02
0bfa56  movbz r5,RL5
0bfa58  shl r5,#0x1
0bfa5a  add r5,#0x71ce
0bfa5e  mov r5,[r5]
0bfa60  jmpi cc_UC,[r5]
0bfb02  LAB_0bfb02: mov r4,0xcdf6
0bfb06  mov r5,[r0+#0x6]
0bfb0a  mov [r5],r4
0bfb0c  mov r4,[r0+#0x8]
0bfb10  movb [r4],0xe1ef
0bfb14  mov r6,[r0+]
0bfb16  mov r7,[r0+]
0bfb18  add r0,#0x6
0bfb1a  rets
*/
