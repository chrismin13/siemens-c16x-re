// FUN_0b68ac @ 0b68ac  (68 bytes)

void FUN_0b68ac(void)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  cVar2 = DAT_00e17d;
  if (cVar2 != '\0') {
    DAT_00e17f = 0;
    cVar1 = DAT_00e17a;
    if (cVar1 == '\0') {
      DAT_00e17c = 8;
      uVar4 = FUN_0983a4(0x6dae,cVar2,8);
      DAT_00e179 = uVar4;
      DAT_00f7f4 = 0;
      uVar3 = DAT_00fd3a;
      DAT_00fd3a = uVar3 & 0xf7ff;
      uVar3 = DAT_00fd3a;
      DAT_00fd3a = uVar3 & 0xfdff;
      DAT_00e17d = 0;
      return;
    }
    cVar2 = DAT_00e17a;
    DAT_00e17a = cVar2 + -1;
    DAT_00f7f4 = 1;
  }
  return;
}


/* ---- disassembly ----
0b68ac  movb RL4,0xe17d
0b68b0  cmpb RL4,#0x0
0b68b2  jmpr cc_EQ,0x0b68ee
0b68b4  movb 0xe17f,0xff1c
0b68b8  movb RL5,0xe17a
0b68bc  cmpb RL5,#0x0
0b68be  jmpr cc_NE,0x0b68e4
0b68c0  movb RL3,#0x8
0b68c2  movb 0xe17c,RL3
0b68c6  mov r12,#0x6dae
0b68ca  movbz r13,RL4
0b68cc  mov r14,#0x8
0b68ce  calls 0x0983a4
0b68d2  movb 0xe179,RL4
0b68d6  mov 0xf7f4,0xff1c
0b68da  bclr 0xfd3a.0xb
0b68dc  bclr 0xfd3a.0x9
0b68de  movb 0xe17d,0xff1c
0b68e2  rets
0b68e4  LAB_0b68e4: addb 0xe17a,0xff1e
0b68e8  mov r4,#0x1
0b68ea  mov 0xf7f4,r4
0b68ee  LAB_0b68ee: rets
*/
