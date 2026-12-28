// FUN_094082 @ 094082  (126 bytes)

void FUN_094082(void)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined1 uVar4;
  ushort uVar5;
  ushort uVar6;
  byte bVar7;
  
  cVar1 = DAT_00e3c4;
  DAT_00e3c4 = cVar1 + '\x05';
  uVar5 = DAT_00fdee;
  uVar6 = PSW;
  PSW = uVar6 & 0xffbf | (uVar5 & 1 ^ 1) << 6;
  uVar5 = PSW;
  if ((uVar5 & 1) != 0) {
    uVar5 = DAT_00fd9a;
    DAT_00fd9a = uVar5 | 0x80;
    uVar5 = DAT_00fdf0;
    DAT_00fdf0 = uVar5 & 0xbfff;
  }
  uVar2 = DAT_00e3ce;
  bVar7 = DAT_00e3ce;
  bVar3 = DAT_00e3cf;
  if (bVar7 != (byte)~bVar3) {
    uVar5 = DAT_00fd9a;
    DAT_00fd9a = uVar5 | 0x80;
    uVar5 = DAT_00fdf0;
    DAT_00fdf0 = uVar5 & 0xbfff;
  }
  uVar4 = DAT_00e3d0;
  bVar7 = FUN_0990e2(uVar4,uVar2);
  if (DAT_003f5b < bVar7) {
    FUN_094002((short)&DAT_00e022,(short)&DAT_00e023,DAT_003f02,DAT_003f11);
    uVar5 = PSW;
    if ((uVar5 & 0x40) != 0) {
      uVar5 = DAT_00fd18;
      DAT_00fd18 = uVar5 | 0x4000;
      uVar5 = DAT_00fdee;
      DAT_00fdee = uVar5 & 0xfffe;
      uVar5 = DAT_00fd18;
      if ((uVar5 & 0x4000) == 0) {
        uVar5 = DAT_00fd9a;
        DAT_00fd9a = uVar5 | 0x80;
        uVar5 = DAT_00fdf0;
        DAT_00fdf0 = uVar5 & 0xbfff;
      }
    }
  }
  else {
    FUN_094046((short)&DAT_00e022,(short)&DAT_00e023);
  }
  cVar1 = DAT_00e3c4;
  DAT_00e3c4 = cVar1 << 1;
  return;
}


/* ---- disassembly ----
094082  mov [-r0],r6
094084  movb RL4,#0x5
094086  addb 0xe3c4,RL4
09408a  bmovn 0xff10.0x6,0xfdee.0x0
09408e  bcmp 0xfd18.0xe,0xff10.0x6
094092  jnb 0xff10.0x0,0x09409a
094096  bset 0xfd9a.0x7
094098  bclr 0xfdf0.0xe
09409a  LAB_09409a: movb RL6,0xe3ce
09409e  movb RL4,0xe3ce
0940a2  movb RL5,0xe3cf
0940a6  cplb RL5
0940a8  cmpb RL4,RL5
0940aa  jmpr cc_EQ,0x0940b0
0940ac  bset 0xfd9a.0x7
0940ae  bclr 0xfdf0.0xe
0940b0  LAB_0940b0: movbz r12,0xe3d0
0940b4  movbz r13,RL6
0940b6  calls 0x0990e2
0940ba  cmpb RL4,0x3f5b
0940be  jmpr cc_ULE,0x0940e6
0940c0  mov r12,#0xe022
0940c4  mov r13,#0xe023
0940c8  movbz r14,0x3f02
0940cc  movbz r15,0x3f11
0940d0  calls 0x094002
0940d4  jnb 0xff10.0x6,0x0940f2
0940d8  bset 0xfd18.0xe
0940da  bclr 0xfdee.0x0
0940dc  jb 0xfd18.0xe,0x0940f2
0940e0  bset 0xfd9a.0x7
0940e2  bclr 0xfdf0.0xe
0940e4  jmpr cc_UC,0x0940f2
0940e6  LAB_0940e6: mov r12,#0xe022
0940ea  mov r13,#0xe023
0940ee  calls 0x094046
0940f2  LAB_0940f2: movbz r4,0xe3c4
0940f6  shl r4,#0x1
0940f8  movb 0xe3c4,RL4
0940fc  mov r6,[r0+]
0940fe  rets
*/
