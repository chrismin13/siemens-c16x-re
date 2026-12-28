// FUN_09597e @ 09597e  (110 bytes)

void FUN_09597e(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  
  cVar2 = DAT_00e3c6;
  DAT_00e3c6 = cVar2 + '\x05';
  uVar3 = DAT_00fdee;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | (uVar3 >> 0xf ^ 1) << 6;
  uVar3 = PSW;
  if ((uVar3 & 1) != 0) {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  uVar3 = DAT_00fd58;
  if ((((uVar3 & 0x4000) == 0) || (bVar1 = DAT_00e2ce, bVar1 <= DAT_003f3f)) ||
     ((DAT_00f54a & 0xf) == 0)) {
    FUN_094046((short)&DAT_00e2cc,(short)&DAT_00e2cd);
  }
  else {
    FUN_094002((short)&DAT_00e2cc,(short)&DAT_00e2cd,DAT_003f10,DAT_003f1f);
    uVar3 = PSW;
    if ((uVar3 & 0x40) != 0) {
      uVar3 = DAT_00fd5c;
      DAT_00fd5c = uVar3 | 8;
      uVar3 = DAT_00fdee;
      DAT_00fdee = uVar3 & 0x7fff;
      uVar3 = DAT_00fd5c;
      if ((uVar3 & 8) == 0) {
        uVar3 = DAT_00fd9a;
        DAT_00fd9a = uVar3 | 0x80;
        uVar3 = DAT_00fdf0;
        DAT_00fdf0 = uVar3 & 0xbfff;
      }
    }
  }
  cVar2 = DAT_00e3c6;
  DAT_00e3c6 = cVar2 << 1;
  return;
}


/* ---- disassembly ----
09597e  movb RL4,#0x5
095980  addb 0xe3c6,RL4
095984  bmovn 0xff10.0x6,0xfdee.0xf
095988  bcmp 0xfd5c.0x3,0xff10.0x6
09598c  jnb 0xff10.0x0,0x095994
095990  bset 0xfd9a.0x7
095992  bclr 0xfdf0.0xe
095994  LAB_095994: jnb 0xfd58.0xe,0x0959d4
095998  movb RL4,0xe2ce
09599c  cmpb RL4,0x3f3f
0959a0  jmpr cc_ULE,0x0959d4
0959a2  movb RL4,0xf54a
0959a6  andb RL4,#0xf
0959aa  cmpb RL4,#0x0
0959ac  jmpr cc_EQ,0x0959d4
0959ae  mov r12,#0xe2cc
0959b2  mov r13,#0xe2cd
0959b6  movbz r14,0x3f10
0959ba  movbz r15,0x3f1f
0959be  calls 0x094002
0959c2  jnb 0xff10.0x6,0x0959e0
0959c6  bset 0xfd5c.0x3
0959c8  bclr 0xfdee.0xf
0959ca  jb 0xfd5c.0x3,0x0959e0
0959ce  bset 0xfd9a.0x7
0959d0  bclr 0xfdf0.0xe
0959d2  jmpr cc_UC,0x0959e0
0959d4  LAB_0959d4: mov r12,#0xe2cc
0959d8  mov r13,#0xe2cd
0959dc  calls 0x094046
0959e0  LAB_0959e0: movbz r4,0xe3c6
0959e4  shl r4,#0x1
0959e6  movb 0xe3c6,RL4
0959ea  rets
*/
