// FUN_0b54ce @ 0b54ce  (72 bytes)

void FUN_0b54ce(void)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 auStack_2 [2];
  
  cVar1 = DAT_00d7dd;
  if (cVar1 == 'U') {
    uVar2 = DAT_00d7df;
    FUN_09aad2((short)&DAT_00d7df,auStack_2,1);
    FUN_0b542a();
  }
  else if (cVar1 == -0x56) {
    uVar3 = DAT_00fdaa;
    if ((uVar3 & 0x4000) == 0) {
      FUN_0b5404();
    }
    else {
      uVar3 = DAT_00fdec;
      if ((uVar3 & 8) != 0) {
        uVar3 = DAT_00fdec;
        DAT_00fdec = uVar3 & 0xfff7;
        FUN_0e82f0(1);
      }
    }
  }
  return;
}


/* ---- disassembly ----
0b54ce  sub r0,#0x2
0b54d0  movb RL4,0xd7dd
0b54d4  cmpb RL4,#0x55
0b54d8  jmpr cc_EQ,0x0b54fa
0b54da  cmpb RL4,#0xaa
0b54de  jmpr cc_EQ,0x0b54e2
0b54e0  jmpr cc_UC,0x0b5512
0b54e2  LAB_0b54e2: jb 0xfdaa.0xe,0x0b54ec
0b54e6  calls 0x0b5404
0b54ea  jmpr cc_UC,0x0b5512
0b54ec  LAB_0b54ec: jnb 0xfdec.0x3,0x0b5512
0b54f0  bclr 0xfdec.0x3
0b54f2  mov r12,#0x1
0b54f4  calls 0x0e82f0
0b54f8  jmpr cc_UC,0x0b5512
0b54fa  LAB_0b54fa: movb RL4,0xd7df
0b54fe  subb RL4,#0x1
0b5500  movb [r0],RL4
0b5502  mov r12,#0xd7df
0b5506  mov r13,r0
0b5508  mov r14,#0x1
0b550a  calls 0x09aad2
0b550e  calls 0x0b542a
0b5512  LAB_0b5512: add r0,#0x2
0b5514  rets
*/
