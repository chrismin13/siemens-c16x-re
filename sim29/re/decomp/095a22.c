// FUN_095a22 @ 095a22  (294 bytes)

void FUN_095a22(void)

{
  short sVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  byte bVar7;
  undefined2 uVar8;
  
  cVar3 = DAT_00e3c4;
  DAT_00e3c4 = cVar3 + '\r';
  uVar4 = DAT_00fdf0;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | (uVar4 & 1 ^ 1) << 6;
  uVar4 = PSW;
  if ((uVar4 & 1) != 0) {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  bVar2 = DAT_00e2ce;
  bVar6 = DAT_00e2d1;
  if (bVar2 != (byte)~bVar6) {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  bVar2 = DAT_00e2c0;
  sVar1 = DAT_00d17a;
  if (sVar1 == -1) {
    bVar6 = 0;
    DAT_00e2d0 = 0;
    if (DAT_003f3d + 0xe < (ushort)bVar2) {
      FUN_094002((short)&DAT_00e2cf,(short)&DAT_00e2d2,DAT_003f06,DAT_003f15);
      uVar4 = PSW;
      if ((uVar4 & 0x40) != 0) {
        uVar4 = DAT_00fd5c;
        DAT_00fd5c = uVar4 | 0x10;
        uVar4 = DAT_00fdf0;
        DAT_00fdf0 = uVar4 & 0xfffe;
        uVar4 = DAT_00fd5c;
        if ((uVar4 & 0x10) == 0) {
          uVar4 = DAT_00fd9a;
          DAT_00fd9a = uVar4 | 0x80;
          uVar4 = DAT_00fdf0;
          DAT_00fdf0 = uVar4 & 0xbfff;
        }
      }
    }
    else {
      FUN_094046((short)&DAT_00e2cf,(short)&DAT_00e2d2);
      bVar6 = 0;
    }
  }
  else {
    uVar8 = FUN_09888e(0x4e1c,0xe,sVar1);
    bVar6 = FUN_098fac(uVar8);
    DAT_00e2d0 = bVar6;
    bVar7 = FUN_0990e2(bVar2,bVar6);
    if (DAT_003f3d < bVar7) {
      FUN_094002((short)&DAT_00e2cf,(short)&DAT_00e2d2,DAT_003f06,DAT_003f15);
      uVar4 = PSW;
      if ((uVar4 & 0x40) != 0) {
        uVar4 = DAT_00fd5c;
        DAT_00fd5c = uVar4 | 0x10;
        uVar4 = DAT_00fdf0;
        DAT_00fdf0 = uVar4 & 0xfffe;
        uVar4 = DAT_00fd5c;
        if ((uVar4 & 0x10) == 0) {
          uVar4 = DAT_00fd9a;
          DAT_00fd9a = uVar4 | 0x80;
          uVar4 = DAT_00fdf0;
          DAT_00fdf0 = uVar4 & 0xbfff;
        }
      }
    }
    else {
      FUN_094046((short)&DAT_00e2cf,(short)&DAT_00e2d2);
    }
  }
  uVar4 = DAT_00fd5c;
  if (((uVar4 & 0x10) == 0) || (bVar6 <= bVar2)) {
    DAT_00e2ce = bVar2;
    DAT_00e2d1 = ~bVar2;
    bVar6 = DAT_00e2ce;
    if (bVar2 != bVar6) {
      uVar4 = DAT_00fd9a;
      DAT_00fd9a = uVar4 | 0x80;
      uVar4 = DAT_00fdf0;
      DAT_00fdf0 = uVar4 & 0xbfff;
    }
  }
  else {
    DAT_00e2ce = bVar6;
    DAT_00e2d1 = ~bVar6;
    bVar2 = DAT_00e2ce;
    if (bVar6 != bVar2) {
      uVar4 = DAT_00fd9a;
      DAT_00fd9a = uVar4 | 0x80;
      uVar4 = DAT_00fdf0;
      DAT_00fdf0 = uVar4 & 0xbfff;
    }
  }
  bVar2 = DAT_00e3c4;
  DAT_00e3c4 = bVar2 >> 2;
  return;
}


/* ---- disassembly ----
095a22  mov [-r0],r9
095a24  mov [-r0],r7
095a26  mov [-r0],r6
095a28  movb RL4,#0xd
095a2a  addb 0xe3c4,RL4
095a2e  bmovn 0xff10.0x6,0xfdf0.0x0
095a32  bcmp 0xfd5c.0x4,0xff10.0x6
095a36  jnb 0xff10.0x0,0x095a3e
095a3a  bset 0xfd9a.0x7
095a3c  bclr 0xfdf0.0xe
095a3e  LAB_095a3e: movb RL4,0xe2ce
095a42  movb RL5,0xe2d1
095a46  cplb RL5
095a48  cmpb RL4,RL5
095a4a  jmpr cc_EQ,0x095a50
095a4c  bset 0xfd9a.0x7
095a4e  bclr 0xfdf0.0xe
095a50  LAB_095a50: movb RL7,0xe2c0
095a54  mov r9,0xd17a
095a58  cmp r9,#0xffff
095a5c  jmpr cc_NC,0x095ab8
095a5e  mov r12,#0x4e1c
095a62  mov r13,#0xe
095a64  mov r14,r9
095a66  calls 0x09888e
095a6a  mov r12,r4
095a6c  calls 0x098fac
095a70  movb RL6,RL4
095a72  movb 0xe2d0,RL4
095a76  movbz r12,RL7
095a78  movbz r13,RL6
095a7a  calls 0x0990e2
095a7e  cmpb RL4,0x3f3d
095a82  jmpr cc_ULE,0x095aaa
095a84  mov r12,#0xe2cf
095a88  mov r13,#0xe2d2
095a8c  movbz r14,0x3f06
095a90  movbz r15,0x3f15
095a94  calls 0x094002
095a98  jnb 0xff10.0x6,0x095b00
095a9c  bset 0xfd5c.0x4
095a9e  bclr 0xfdf0.0x0
095aa0  jb 0xfd5c.0x4,0x095b00
095aa4  bset 0xfd9a.0x7
095aa6  bclr 0xfdf0.0xe
095aa8  jmpr cc_UC,0x095b00
095aaa  LAB_095aaa: mov r12,#0xe2cf
095aae  mov r13,#0xe2d2
095ab2  calls 0x094046
095ab6  jmpr cc_UC,0x095b00
095ab8  LAB_095ab8: movb RL4,#0x0
095aba  movb RL6,RL4
095abc  movb 0xe2d0,RL4
095ac0  movbz r4,0x3f3d
095ac4  add r4,#0xe
095ac8  movbz r5,RL7
095aca  cmp r5,r4
095acc  jmpr cc_ULE,0x095af4
095ace  mov r12,#0xe2cf
095ad2  mov r13,#0xe2d2
095ad6  movbz r14,0x3f06
095ada  movbz r15,0x3f15
095ade  calls 0x094002
095ae2  jnb 0xff10.0x6,0x095b00
095ae6  bset 0xfd5c.0x4
095ae8  bclr 0xfdf0.0x0
095aea  jb 0xfd5c.0x4,0x095b00
095aee  bset 0xfd9a.0x7
095af0  bclr 0xfdf0.0xe
095af2  jmpr cc_UC,0x095b00
095af4  LAB_095af4: mov r12,#0xe2cf
095af8  mov r13,#0xe2d2
095afc  calls 0x094046
095b00  LAB_095b00: jnb 0xfd5c.0x4,0x095b20
095b04  cmpb RL6,RL7
095b06  jmpr cc_ULE,0x095b20
095b08  movb 0xe2ce,RL6
095b0c  movb RL4,RL6
095b0e  cplb RL4
095b10  movb 0xe2d1,RL4
095b14  cmpb RL6,0xe2ce
095b18  jmpr cc_EQ,0x095b36
095b1a  bset 0xfd9a.0x7
095b1c  bclr 0xfdf0.0xe
095b1e  jmpr cc_UC,0x095b36
095b20  LAB_095b20: movb 0xe2ce,RL7
095b24  movb RL4,RL7
095b26  cplb RL4
095b28  movb 0xe2d1,RL4
095b2c  cmpb RL7,0xe2ce
095b30  jmpr cc_EQ,0x095b36
095b32  bset 0xfd9a.0x7
095b34  bclr 0xfdf0.0xe
095b36  LAB_095b36: movbz r4,0xe3c4
095b3a  shr r4,#0x2
095b3c  movb 0xe3c4,RL4
095b40  mov r6,[r0+]
095b42  mov r7,[r0+]
095b44  mov r9,[r0+]
095b46  rets
*/
