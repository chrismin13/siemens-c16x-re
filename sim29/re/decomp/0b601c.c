// imm_challenge_cipher @ 0b601c  (292 bytes)

/* 32-bit PATS challenge-response cipher using 8-byte key 0xD7D1..0xD7D8 -> expected response
   0xD7EA..0xD7ED */

void imm_challenge_cipher(short param_1,short param_2)

{
  ushort uVar1;
  ushort uVar2;
  byte *pbVar3;
  byte bVar4;
  byte bVar5;
  byte local_6 [4];
  
  bVar4 = DAT_00d7d8;
  bVar5 = DAT_00d7d7;
  uVar1 = param_2 + (ushort)bVar4 * 0x100 + (ushort)bVar5;
  bVar4 = DAT_00d7d6;
  bVar5 = DAT_00d7d5;
  uVar2 = param_1 + (ushort)bVar4 * 0x100 + (ushort)bVar5;
  bVar5 = 0;
  do {
    pbVar3 = local_6 + bVar5;
    *(char *)((uint3)((ushort)pbVar3 & 0x3fff) + 0xf0000) =
         *(char *)((uint3)((ushort)pbVar3 & 0x3fff) + 0xf0000) * '\r';
    *(byte *)((uint3)((ushort)pbVar3 & 0x3fff) + 0xf0000) =
         (*(byte *)((uint3)((ushort)pbVar3 & 0x3fff) + 0xf0000) >> 1) +
         *(char *)((uint3)((ushort)pbVar3 & 0x3fff) + 0xf0000) * -0x80;
    *(byte *)((uint3)((ushort)pbVar3 & 0x3fff) + 0xf0000) =
         *(byte *)((uint3)((ushort)pbVar3 & 0x3fff) + 0xf0000) ^ (&v_imm_key_nvm)[bVar5];
    bVar5 = bVar5 + 1;
  } while (bVar5 < 4);
  local_6[0] = (byte)uVar2;
  local_6[1] = (byte)(uVar2 >> 8);
  local_6[2] = (byte)uVar1;
  local_6[3] = (byte)(uVar1 >> 8);
  if ((uVar2 & 1) == 0) {
    DAT_00d7ec = local_6[3] << 4 | (byte)((short)(local_6[3] & 0xf0) >> 4);
    DAT_00d7ed = (byte)((uVar1 & 0xf) << 4) | (byte)((short)(uVar1 & 0xf0) >> 4);
    DAT_00d7ea = local_6[0];
    DAT_00d7eb = local_6[1];
  }
  else {
    DAT_00d7ea = local_6[1] << 4 | (byte)((short)(local_6[1] & 0xf0) >> 4);
    DAT_00d7eb = (byte)((uVar2 & 0xf) << 4) | (byte)((short)(uVar2 & 0xf0) >> 4);
    DAT_00d7ec = local_6[2];
    DAT_00d7ed = local_6[3];
  }
  return;
}


/* ---- disassembly ----
0b601c  mov [-r0],r6
0b601e  sub r0,#0x4
0b6020  movbz r14,0xd7d8
0b6024  shl r14,#0x8
0b6026  movbz r4,0xd7d7
0b602a  add r14,r4
0b602c  mov r4,r12
0b602e  mov r5,r13
0b6030  mov r4,r5
0b6032  mov r5,0xff1c
0b6036  add r4,r14
0b6038  mov r14,r4
0b603a  mov r4,r14
0b603c  shr r4,#0x8
0b603e  movb [r0+#0x3],RL4
0b6042  mov r5,r14
0b6044  movb [r0+#0x2],RL5
0b6048  movbz r14,0xd7d6
0b604c  shl r14,#0x8
0b604e  movbz r4,0xd7d5
0b6052  add r14,r4
0b6054  mov r4,r12
0b6056  add r4,r14
0b6058  mov r14,r4
0b605a  mov r4,r14
0b605c  shr r4,#0x8
0b605e  movb [r0+#0x1],RL4
0b6062  mov r3,r14
0b6064  movb [r0],RL3
0b6066  movb RL6,#0x0
0b6068  LAB_0b6068: mov r4,#0xd
0b606a  mov r15,r0
0b606c  movbz r5,RL6
0b606e  add r15,r5
0b6070  movb RL5,[r15]
0b6072  movbz r5,RL5
0b6074  mulu r5,r4
0b6076  mov r5,0xfe0e
0b607a  movb [r15],RL5
0b607c  movb RL4,[r15]
0b607e  movbz r4,RL4
0b6080  shr r4,#0x1
0b6082  mov r2,r15
0b6084  movb RL5,[r2]
0b6086  andb RL5,#0x1
0b6088  movbz r5,RL5
0b608a  shl r5,#0x7
0b608c  addb RL4,RL5
0b608e  movb [r15],RL4
0b6090  movb RL4,RL6
0b6092  movbz r4,RL4
0b6094  movb RL5,[r4+#0xd7d1]
0b6098  movb RL4,[r15]
0b609a  xorb RL4,RL5
0b609c  movb [r15],RL4
0b609e  addb RL6,#0x1
0b60a0  cmpb RL6,#0x4
0b60a2  jmpr cc_C,0x0b6068
0b60a4  movb RL4,[r0]
0b60a6  movbz r4,RL4
0b60a8  and r4,#0x1
0b60aa  cmp r4,#0x0
0b60ac  jmpr cc_EQ,0x0b60f6
0b60ae  movb RL4,[r0+#0x1]
0b60b2  movbz r4,RL4
0b60b4  and r4,#0xf
0b60b8  shl r4,#0x4
0b60ba  movb RL5,[r0+#0x1]
0b60be  movbz r5,RL5
0b60c0  and r5,#0xf0
0b60c4  ashr r5,#0x4
0b60c6  or r4,r5
0b60c8  movb 0xd7ea,RL4
0b60cc  movb RL5,[r0]
0b60ce  movbz r4,RL5
0b60d0  and r4,#0xf
0b60d4  shl r4,#0x4
0b60d6  movbz r5,RL5
0b60d8  and r5,#0xf0
0b60dc  ashr r5,#0x4
0b60de  or r4,r5
0b60e0  movb 0xd7eb,RL4
0b60e4  movb RL5,[r0+#0x2]
0b60e8  movb 0xd7ec,RL5
0b60ec  movb RL3,[r0+#0x3]
0b60f0  movb 0xd7ed,RL3
0b60f4  jmpr cc_UC,0x0b613a
0b60f6  LAB_0b60f6: movb RL4,[r0+#0x3]
0b60fa  movbz r4,RL4
0b60fc  and r4,#0xf
0b6100  shl r4,#0x4
0b6102  movb RL5,[r0+#0x3]
0b6106  movbz r5,RL5
0b6108  and r5,#0xf0
0b610c  ashr r5,#0x4
0b610e  or r4,r5
0b6110  movb 0xd7ec,RL4
0b6114  movb RL5,[r0+#0x2]
0b6118  movbz r4,RL5
0b611a  and r4,#0xf
0b611e  shl r4,#0x4
0b6120  movbz r5,RL5
0b6122  and r5,#0xf0
0b6126  ashr r5,#0x4
0b6128  or r4,r5
0b612a  movb 0xd7ed,RL4
0b612e  movb 0xd7ea,[r0]
0b6132  movb RL5,[r0+#0x1]
0b6136  movb 0xd7eb,RL5
0b613a  LAB_0b613a: add r0,#0x4
0b613c  mov r6,[r0+]
0b613e  rets
*/
