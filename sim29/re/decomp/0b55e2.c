// FUN_0b55e2 @ 0b55e2  (44 bytes)

void FUN_0b55e2(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  cVar1 = DAT_00d7dd;
  if (cVar1 != '3') {
    bVar2 = DAT_00d7f8;
    DAT_00d7f8 = bVar2 & 0xfe;
    bVar2 = DAT_00d7f8;
    DAT_00d7f8 = bVar2 & 0xdf;
    uVar3 = DAT_00fdec;
    if ((uVar3 & 8) != 0) {
      uVar3 = DAT_00fdec;
      DAT_00fdec = uVar3 & 0xfff7;
      FUN_0e82f0(1);
    }
    FUN_0b558e();
  }
  return;
}


/* ---- disassembly ----
0b55e2  movb RL4,0xd7dd
0b55e6  cmpb RL4,#0x33
0b55ea  jmpr cc_EQ,0x0b560c
0b55ec  movb RL5,#0xfe
0b55f0  andb 0xd7f8,RL5
0b55f4  movb RL3,#0xdf
0b55f8  andb 0xd7f8,RL3
0b55fc  jnb 0xfdec.0x3,0x0b5608
0b5600  bclr 0xfdec.0x3
0b5602  mov r12,#0x1
0b5604  calls 0x0e82f0
0b5608  LAB_0b5608: calls 0x0b558e
0b560c  LAB_0b560c: rets
*/
