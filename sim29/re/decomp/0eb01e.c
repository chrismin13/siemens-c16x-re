// FUN_0eb01e @ 0eb01e  (238 bytes)

void FUN_0eb01e(void)

{
  byte bVar1;
  undefined2 uVar2;
  bool bVar3;
  undefined1 *puVar4;
  ushort uVar5;
  char cVar6;
  byte bVar7;
  ushort uVar8;
  short sVar9;
  ushort unaff_r8;
  ushort uVar10;
  
  uVar10 = unaff_r8 & 0xfffd;
  bVar3 = false;
  while( true ) {
    uVar8 = C1IR;
    uVar8 = uVar8 & 0xff;
    if (uVar8 == 0) break;
    DAT_00f9d8 = 0;
    if (uVar8 == 1) {
      uVar8 = C1CSR;
      uVar2 = PSW;
      if ((bool)((byte)uVar10 & 1 ^ (byte)uVar2 & 1)) {
        uVar5 = uVar10 & 1;
        uVar10 = uVar8 >> 0xf;
        if (uVar5 == 1) {
          bVar7 = DAT_00f9da;
          DAT_00f9da = bVar7 | 4;
        }
        else {
          bVar7 = DAT_00f9da;
          DAT_00f9da = bVar7 | 8;
        }
      }
      if ((short)(uVar8 << 1) < 0) {
        bVar7 = DAT_00f9da;
        DAT_00f9da = bVar7 | 0x10;
      }
    }
    else {
      if (uVar8 == 2) {
        sVar9 = 0xe;
        uVar8 = (ushort)&C1MCR15;
        uVar5 = C1MCR15;
        if ((uVar5 | 0xfcff) == 0xfeff) {
          uVar5 = (ushort)&DAT_00f579;
          cVar6 = '\b';
          puVar4 = (undefined1 *)((short)&C1MCFG15 + 1);
          do {
            *(undefined1 *)(uint3)uVar5 = *puVar4;
            uVar5 = uVar5 + 1;
            cVar6 = cVar6 + -1;
            puVar4 = puVar4 + 1;
          } while (cVar6 != '\0');
          uVar5 = C1MCFG15;
          DAT_00f9f4 = (uVar5 & 0xf0) >> 4;
          C1MCR15 = 0xfffd;
          C1MCR15 = 0x7dff;
        }
      }
      else {
        sVar9 = uVar8 - 3;
        uVar8 = (short)&C1MCR1 + sVar9 * 0x10;
        *(undefined2 *)(uint3)uVar8 = 0xfffd;
      }
      if ((*(byte *)(uint3)(uVar8 + 6) & 8) == 0) {
        bVar7 = 2;
        uVar8 = DAT_00f9de;
        DAT_00f9de = uVar8 | 0x8000U >> sVar9;
      }
      else {
        bVar7 = 1;
        uVar8 = DAT_00f9dc;
        DAT_00f9dc = uVar8 | 0x8000U >> sVar9;
        if (sVar9 == 0) {
          DAT_00f576 = DAT_00f576 + '\x01';
        }
      }
      bVar1 = DAT_00f9da;
      DAT_00f9da = bVar1 | bVar7;
    }
    bVar3 = true;
  }
  if (bVar3) {
    uVar8 = DAT_00fd04;
    uVar10 = DAT_00fd00;
    uVar5 = DAT_00fd04;
    DAT_00fd04 = uVar5 & 0xfffb | uVar8 & 4 | uVar10 & 4;
    uVar2 = DAT_00fd00;
    uVar8 = DAT_00fd02;
    uVar10 = DAT_00fd00;
    DAT_00fd00 = uVar10 & 0xfffb | uVar8 & 4;
  }
  return;
}


/* ---- disassembly ----
0eb01e  scxt 0xfe10,#0xfbc0
0eb022  nop
0eb024  bclr r8.0x1
0eb026  mov r3,#0xef00
0eb02a  mov r4,#0xef02
0eb02e  LAB_0eb02e: mov r0,[r4]
0eb030  and r0,#0xff
0eb034  jmpr cc_EQ,0x0eb0fc
0eb036  bset r8.0x1
0eb038  movb RL2,#0x0
0eb03a  movb 0xf9d8,RL2
0eb03e  cmp r0,#0x1
0eb040  jmpr cc_NE,0x0eb06e
0eb042  mov r0,[r3]
0eb044  bcmp r8.0x0,0xff10.0x0
0eb048  jmpr cc_NN,0x0eb05e
0eb04a  bmov r8.0x0,r0.0xf
0eb04e  jmpr cc_NN,0x0eb058
0eb050  movb RL2,#0x4
0eb052  orb 0xf9da,RL2
0eb056  jmpr cc_UC,0x0eb05e
0eb058  LAB_0eb058: movb RL2,#0x8
0eb05a  orb 0xf9da,RL2
0eb05e  LAB_0eb05e: shl r0,#0x1
0eb060  jmpr cc_NN,0x0eb06c
0eb062  movb RL2,#0x10
0eb066  orb 0xf9da,RL2
0eb06a  jmpr cc_UC,0x0eb06c
0eb06c  LAB_0eb06c: jmpr cc_UC,0x0eb0fa
0eb06e  LAB_0eb06e: cmp r0,#0x2
0eb070  jmpr cc_NE,0x0eb0b8
0eb072  mov r6,#0xe
0eb074  mov r0,r6
0eb076  shl r0,#0x4
0eb078  mov r5,#0xef10
0eb07c  add r5,r0
0eb07e  mov r0,[r5]
0eb080  or r0,#0xfcff
0eb084  cmp r0,#0xfeff
0eb088  jmpr cc_NE,0x0eb0b6
0eb08a  mov r0,r5
0eb08c  add r0,#0x7
0eb08e  mov r1,#0xf579
0eb092  movb RL2,#0x8
0eb094  LAB_0eb094: movb [r1],[r0+]
0eb096  add r1,#0x1
0eb098  subb RL2,#0x1
0eb09a  jmpr cc_NE,0x0eb094
0eb09c  mov r0,[r5+#0x6]
0eb0a0  and r0,#0xf0
0eb0a4  shr r0,#0x4
0eb0a6  mov 0xf9f4,r0
0eb0aa  mov r0,#0xfffd
0eb0ae  mov [r5],r0
0eb0b0  mov r0,#0x7dff
0eb0b4  mov [r5],r0
0eb0b6  LAB_0eb0b6: jmpr cc_UC,0x0eb0cc
0eb0b8  LAB_0eb0b8: mov r6,r0
0eb0ba  sub r6,#0x3
0eb0bc  mov r0,r6
0eb0be  shl r0,#0x4
0eb0c0  mov r5,#0xef10
0eb0c4  add r5,r0
0eb0c6  mov r0,#0xfffd
0eb0ca  mov [r5],r0
0eb0cc  LAB_0eb0cc: mov r7,#0x8000
0eb0d0  shr r7,r6
0eb0d2  movb RL2,[r5+#0x6]
0eb0d6  andb RL2,#0x8
0eb0da  jmpr cc_EQ,0x0eb0f0
0eb0dc  movb RL2,#0x1
0eb0de  or 0xf9dc,r7
0eb0e2  cmp r6,#0x0
0eb0e4  jmpr cc_NE,0x0eb0ee
0eb0e6  movb RH2,#0x1
0eb0e8  addb 0xf576,RH2
0eb0ec  jmpr cc_UC,0x0eb0ee
0eb0ee  LAB_0eb0ee: jmpr cc_UC,0x0eb0f6
0eb0f0  LAB_0eb0f0: movb RL2,#0x2
0eb0f2  or 0xf9de,r7
0eb0f6  LAB_0eb0f6: orb 0xf9da,RL2
0eb0fa  LAB_0eb0fa: jmpr cc_UC,0x0eb02e
0eb0fc  LAB_0eb0fc: jnb r8.0x1,0x0eb108
0eb100  bor 0xfd04.0x2,0xfd00.0x2
0eb104  bmov 0xfd00.0x2,0xfd02.0x2
0eb108  LAB_0eb108: pop 0xfe10
0eb10a  reti
*/
