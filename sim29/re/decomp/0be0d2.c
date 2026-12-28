// FUN_0be0d2 @ 0be0d2  (132 bytes)

void FUN_0be0d2(ushort param_1,ushort param_2,ushort param_3,ushort param_4,ushort unaff_00000000)

{
  short sVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  
  if (unaff_00000000 < 0x100) {
    DAT_00e1b3 = (char)unaff_00000000;
  }
  else {
    DAT_00e1b3 = 0xff;
  }
  sVar1 = param_1 + (param_2 & 0xff);
  DAT_00cdda = sVar1;
  DAT_00e1b4 = 0;
  DAT_00cdd8 = sVar1;
  uVar2 = DAT_00cdda;
  *(undefined2 *)(uint3)param_3 = uVar2;
  DAT_00e1b6 = 0;
  DAT_00e1b7 = 0;
  DAT_00e1c1 = 0;
  DAT_00e1b5 = 0;
  if (6 < (byte)(*(char *)(uint3)param_1 - 1U)) {
    uVar3 = DAT_00e1b4;
    *(undefined1 *)(uint3)param_4 = uVar3;
    return;
  }
                    /* WARNING: Could not emulate address calculation at 0x0be13c */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)((ushort)(byte)(*(char *)(uint3)param_1 - 1U) * 2 + 0x7074 & 0x3fff)
            | 0xb0000))(0);
  return;
}


/* ---- disassembly ----
0be0d2  mov [-r0],r15
0be0d4  mov [-r0],r14
0be0d6  mov [-r0],r9
0be0d8  mov [-r0],r8
0be0da  mov [-r0],r7
0be0dc  mov [-r0],r6
0be0de  sub r0,#0x2
0be0e0  mov r7,r13
0be0e2  mov r8,r12
0be0e4  mov r9,[r0+#0xe]
0be0e8  cmp r9,#0xff
0be0ec  jmpr cc_ULE,0x0be0f4
0be0ee  movb 0xe1b3,0xff1e
0be0f2  jmpr cc_UC,0x0be0fa
0be0f4  LAB_0be0f4: mov r4,r9
0be0f6  movb 0xe1b3,RL4
0be0fa  LAB_0be0fa: movbz r4,RL7
0be0fc  mov r1,r8
0be0fe  add r1,r4
0be100  mov 0xcdda,r1
0be104  movb 0xe1b4,0xff1c
0be108  mov 0xcdd8,r1
0be10c  mov r4,0xcdda
0be110  mov r5,[r0+#0xa]
0be114  mov [r5],r4
0be116  movb 0xe1b6,0xff1c
0be11a  movb 0xe1b7,0xff1c
0be11e  movb 0xe1c1,0xff1c
0be122  movb 0xe1b5,0xff1c
0be126  mov r4,#0x0
0be128  mov [r0],r4
0be12a  movb RL4,[r8]
0be12c  subb RL4,#0x1
0be12e  cmpb RL4,#0x6
0be130  jmpa cc_UGT,0x0bf258
0be134  movbz r4,RL4
0be136  shl r4,#0x1
0be138  add r4,#0x7074
0be13c  mov r4,[r4]
0be13e  jmpi cc_UC,[r4]
0bf258  LAB_0bf258: mov r4,[r0+#0xc]
0bf25c  movb [r4],0xe1b4
0bf260  add r0,#0x2
0bf262  mov r6,[r0+]
0bf264  mov r7,[r0+]
0bf266  mov r8,[r0+]
0bf268  mov r9,[r0+]
0bf26a  add r0,#0x4
0bf26c  rets
*/
