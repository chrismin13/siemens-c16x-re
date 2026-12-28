// FUN_0b0634 @ 0b0634  (314 bytes)

void FUN_0b0634(short param_1)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  ushort uVar6;
  
  if ((*(ushort *)(uint3)*(ushort *)(uint3)(param_1 * 10 + 0x631c) & 0x80) == 0) {
    bVar4 = DAT_00c3d0;
    sVar2 = (ushort)bVar4 * 10;
    cVar3 = DAT_00c3d0;
    DAT_00c3d0 = cVar3 + '\x01';
    uVar1 = *(ushort *)(uint3)(param_1 * 10 + 0x631c);
    *(ushort *)(uint3)uVar1 = *(ushort *)(uint3)uVar1 & 0xff7f | 0x80;
    *(short *)(uint3)(ushort)((short)&DAT_00c3ec + sVar2) = param_1;
    *(undefined1 *)(uint3)(ushort)((short)&UNK_00c3f0 + sVar2) = 1;
    *(undefined1 *)(uint3)(ushort)((short)&DAT_00c3f1 + sVar2) = DAT_00190f;
    FUN_0afca0(bVar4);
    FUN_0afdc4(bVar4);
    uVar5 = FUN_0b08d2(bVar4);
    *(undefined1 *)(uint3)(ushort)((short)&DAT_00c3f3 + sVar2) = uVar5;
    uVar1 = DAT_00fd34;
    if ((uVar1 & 0x4000) != 0) {
      uVar1 = (short)&DAT_00c3ee + sVar2;
      *(ushort *)(uint3)uVar1 = *(ushort *)(uint3)uVar1 & 0xffbf | 0x40;
    }
    uVar1 = (short)&DAT_00c3ee + sVar2;
    *(ushort *)(uint3)uVar1 = *(ushort *)(uint3)uVar1 & 0xfbff | 0x400;
    uVar1 = (short)&DAT_00c3ee + (ushort)bVar4 * 10;
    *(ushort *)(uint3)uVar1 = *(ushort *)(uint3)uVar1 & 0xffdf | 0x20;
  }
  else {
    bVar4 = FUN_0b04e2(param_1);
    if (bVar4 < 10) {
      sVar2 = (ushort)bVar4 * 10;
      uVar1 = (short)&UNK_00c3f0 + sVar2;
      uVar6 = *(byte *)(uint3)uVar1 + 1;
      if (0xff < uVar6) {
        uVar6 = 0xff;
      }
      *(char *)(uint3)uVar1 = (char)uVar6;
      *(undefined1 *)(uint3)(ushort)((short)&DAT_00c3f1 + sVar2) = DAT_00190f;
      FUN_0afdc4(bVar4);
      uVar5 = FUN_0b08d2(bVar4);
      *(undefined1 *)(uint3)(ushort)((short)&DAT_00c3f3 + sVar2) = uVar5;
      uVar1 = (short)&DAT_00c3ee + (ushort)bVar4 * 10;
      *(ushort *)(uint3)uVar1 = *(ushort *)(uint3)uVar1 & 0xffdf | 0x20;
      if ((*(ushort *)(uint3)(ushort)((short)&DAT_00c3ee + sVar2) & 0x100) != 0) {
        *(ushort *)(uint3)uVar1 = *(ushort *)(uint3)uVar1 & 0xfeff;
        *(ushort *)(uint3)uVar1 = *(ushort *)(uint3)uVar1 & 0xfbff | 0x400;
        FUN_0afca0(bVar4);
      }
    }
  }
  return;
}


/* ---- disassembly ----
0b0634  mov [-r0],r9
0b0636  mov [-r0],r8
0b0638  mov [-r0],r7
0b063a  mov [-r0],r6
0b063c  mov r7,r12
0b063e  mov r4,#0x631c
0b0642  mov r5,r7
0b0644  shl r5,#0x2
0b0646  add r5,r7
0b0648  shl r5,#0x1
0b064a  add r4,r5
0b064c  mov r5,[r4]
0b064e  mov r4,[r5]
0b0650  jnb r4.0x7,0x0b06dc
0b0654  mov r12,r7
0b0656  calls 0x0b04e2
0b065a  movb RL6,RL4
0b065c  cmpb RL6,#0xa
0b0660  jmpa cc_NC,0x0b0764
0b0664  mov r9,#0xc3ea
0b0668  movbz r4,RL6
0b066a  mov r5,r4
0b066c  shl r5,#0x2
0b066e  add r5,r4
0b0670  shl r5,#0x1
0b0672  add r9,r5
0b0674  mov r1,r9
0b0676  add r1,#0x6
0b0678  movb RL4,[r1]
0b067a  movbz r8,RL4
0b067c  add r8,#0x1
0b067e  cmp r8,#0xff
0b0682  jmpr cc_ULE,0x0b0688
0b0684  mov r8,#0xff
0b0688  LAB_0b0688: mov r4,r8
0b068a  movb [r1],RL4
0b068c  movb RL4,0x190f
0b0690  movb [r9+#0x7],RL4
0b0694  movbz r12,RL6
0b0696  calls 0x0afdc4
0b069a  movbz r12,RL6
0b069c  calls 0x0b08d2
0b06a0  movb [r9+#0x9],RL4
0b06a4  mov r1,#0xc3ee
0b06a8  movbz r4,RL6
0b06aa  mov r5,r4
0b06ac  shl r5,#0x2
0b06ae  add r5,r4
0b06b0  shl r5,#0x1
0b06b2  add r1,r5
0b06b4  mov r4,[r1]
0b06b6  bfldl r4,#0x20,#0x20
0b06ba  mov [r1],r4
0b06bc  mov r4,[r9+#0x4]
0b06c0  jnb r4.0x8,0x0b0764
0b06c4  mov r4,[r1]
0b06c6  and r4,#0xfeff
0b06ca  mov [r1],r4
0b06cc  mov r4,[r1]
0b06ce  bfldh r4,#0x4,#0x4
0b06d2  mov [r1],r4
0b06d4  movbz r12,RL6
0b06d6  calls 0x0afca0
0b06da  jmpr cc_UC,0x0b0764
0b06dc  LAB_0b06dc: movb RL6,0xc3d0
0b06e0  mov r9,#0xc3ea
0b06e4  movbz r4,RL6
0b06e6  mov r5,r4
0b06e8  shl r5,#0x2
0b06ea  add r5,r4
0b06ec  shl r5,#0x1
0b06ee  add r9,r5
0b06f0  subb 0xc3d0,0xff1e
0b06f4  mov r4,r7
0b06f6  shl r4,#0x2
0b06f8  add r4,r7
0b06fa  shl r4,#0x1
0b06fc  mov r5,[r4+#0x631c]
0b0700  mov r4,[r5]
0b0702  bfldl r4,#0x80,#0x80
0b0706  mov [r5],r4
0b0708  mov [r9+#0x2],r7
0b070c  movb RL4,#0x1
0b070e  movb [r9+#0x6],RL4
0b0712  movb RL4,0x190f
0b0716  movb [r9+#0x7],RL4
0b071a  movbz r12,RL6
0b071c  calls 0x0afca0
0b0720  movbz r12,RL6
0b0722  calls 0x0afdc4
0b0726  movbz r12,RL6
0b0728  calls 0x0b08d2
0b072c  movb [r9+#0x9],RL4
0b0730  jnb 0xfd34.0xe,0x0b0740
0b0734  mov r4,r9
0b0736  add r4,#0x4
0b0738  mov r5,[r4]
0b073a  bfldl r5,#0x40,#0x40
0b073e  mov [r4],r5
0b0740  LAB_0b0740: mov r4,r9
0b0742  add r4,#0x4
0b0744  mov r5,[r4]
0b0746  bfldh r5,#0x4,#0x4
0b074a  mov [r4],r5
0b074c  mov r4,#0xc3ee
0b0750  movbz r5,RL6
0b0752  mov r2,r5
0b0754  shl r2,#0x2
0b0756  add r2,r5
0b0758  shl r2,#0x1
0b075a  add r4,r2
0b075c  mov r5,[r4]
0b075e  bfldl r5,#0x20,#0x20
0b0762  mov [r4],r5
0b0764  LAB_0b0764: mov r6,[r0+]
0b0766  mov r7,[r0+]
0b0768  mov r8,[r0+]
0b076a  mov r9,[r0+]
0b076c  rets
*/
