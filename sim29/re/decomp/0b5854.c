// FUN_0b5854 @ 0b5854  (180 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0b5854(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined1 auStack_2 [2];
  
  uVar2 = DAT_00fd0a;
  if ((uVar2 & 0x100) != 0) {
    FUN_0b64fe();
  }
  uVar2 = DAT_00fd0a;
  if ((uVar2 & 0x200) != 0) {
    FUN_0b576e();
  }
  if (*(char *)((uint3)(_DAT_000212 + 8) +
               (uint3)(_DAT_000214 + (ushort)(0xfff7 < _DAT_000212)) * 0x10000) == 'j') {
    DAT_00d7f4 = 5;
    FUN_09aad2((short)&DAT_00d7d0,auStack_2,1);
    FUN_09a69e();
    uVar2 = DAT_00fdfe;
    DAT_00fdfe = uVar2 & 0xffef;
    DAT_00e7ae = 1;
    DAT_00e7af = 2;
    uVar2 = DAT_00fdec;
    DAT_00fdec = uVar2 | 0x10;
    uVar2 = DAT_00fdfe;
    DAT_00fdfe = uVar2 | 8;
    DAT_00e7ac = 2;
    DAT_00e7ad = 3;
    FUN_09aab2((short)&DAT_00e7a9,(short)&UNK_00e7aa,(short)&UNK_00e7ab,1);
  }
  else {
    DAT_00d7f4 = 0;
    FUN_0b6140();
    uVar3 = DAT_00fdec;
    uVar2 = DAT_00fdaa;
    uVar4 = DAT_00fdec;
    DAT_00fdec = uVar4 & 0xffef | ((uVar2 & 0x2000) >> 0xd) << 4;
    FUN_0b661c();
    uVar2 = DAT_00fdec;
    DAT_00fdec = uVar2 & 0xf7ff;
    uVar2 = DAT_00fdec;
    DAT_00fdec = uVar2 & 0xefff;
    FUN_0b54ce();
    bVar1 = DAT_00d7f6;
    DAT_00d7f6 = bVar1 & 0xfe;
    bVar1 = DAT_00d7f6;
    DAT_00d7f6 = bVar1 & 0xfd;
    FUN_0b5708();
    uVar2 = DAT_00fd22;
    DAT_00fd22 = uVar2 & 0xfbff;
    DAT_00d7c8 = 0;
  }
  return;
}


/* ---- disassembly ----
0b5854  sub r0,#0x2
0b5856  jnb 0xfd0a.0x8,0x0b585e
0b585a  calls 0x0b64fe
0b585e  LAB_0b585e: jnb 0xfd0a.0x9,0x0b5866
0b5862  calls 0x0b576e
0b5866  LAB_0b5866: extp 0x0, #0x1
0b586a  mov r4,0x212
0b586e  extp 0x0, #0x1
0b5872  mov r5,0x214
0b5876  add r4,#0x8
0b587a  addc r5,#0x0
0b587c  exts r5, #0x1
0b587e  movb RL3,[r4]
0b5880  cmpb RL3,#0x6a
0b5884  jmpr cc_NE,0x0b58d2
0b5886  movb RL4,#0x5
0b5888  movb 0xd7f4,RL4
0b588c  movb RL5,#0x0
0b588e  movb [r0],RL5
0b5890  mov r12,#0xd7d0
0b5894  mov r13,r0
0b5896  mov r14,#0x1
0b5898  calls 0x09aad2
0b589c  calls 0x09a69e
0b58a0  bclr 0xfdfe.0x4
0b58a2  movb RL4,#0x1
0b58a4  movb 0xe7ae,RL4
0b58a8  movb RL5,#0x2
0b58aa  movb 0xe7af,RL5
0b58ae  bset 0xfdec.0x4
0b58b0  bset 0xfdfe.0x3
0b58b2  movb RL3,#0x2
0b58b4  movb 0xe7ac,RL3
0b58b8  movb RL2,#0x3
0b58ba  movb 0xe7ad,RL2
0b58be  mov r12,#0xe7a9
0b58c2  mov r13,#0xe7aa
0b58c6  mov r14,#0xe7ab
0b58ca  mov r15,#0x1
0b58cc  calls 0x09aab2
0b58d0  jmpr cc_UC,0x0b5904
0b58d2  LAB_0b58d2: movb 0xd7f4,0xff1c
0b58d6  calls 0x0b6140
0b58da  bmov 0xfdec.0x4,0xfdaa.0xd
0b58de  calls 0x0b661c
0b58e2  bclr 0xfdec.0xb
0b58e4  bclr 0xfdec.0xc
0b58e6  calls 0x0b54ce
0b58ea  movb RL4,#0xfe
0b58ee  andb 0xd7f6,RL4
0b58f2  movb RL4,#0xfd
0b58f6  andb 0xd7f6,RL4
0b58fa  calls 0x0b5708
0b58fe  bclr 0xfd22.0xa
0b5900  mov 0xd7c8,0xff1c
0b5904  LAB_0b5904: add r0,#0x2
0b5906  rets
*/
