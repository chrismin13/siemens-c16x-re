// FUN_0942e6 @ 0942e6  (306 bytes)

void FUN_0942e6(void)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  undefined2 uVar5;
  ushort uVar6;
  byte bVar7;
  byte bVar8;
  
  bVar7 = DAT_003f47;
  cVar4 = DAT_00e3c6;
  DAT_00e3c6 = cVar4 + '\r';
  uVar1 = DAT_00fd58;
  if (((uVar1 & 0x8000) != 0) && (uVar1 = DAT_00fd88, (uVar1 & 0x20) != 0)) {
    bVar2 = DAT_00e0f2;
    bVar8 = DAT_00e0f5;
    if (bVar2 != (byte)~bVar8) {
      uVar1 = DAT_00fd9a;
      DAT_00fd9a = uVar1 | 0x80;
      uVar1 = DAT_00fdf0;
      DAT_00fdf0 = uVar1 & 0xbfff;
    }
    uVar5 = DAT_00fd2c;
    uVar1 = DAT_00fd2c;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar1 & 0x1000) >> 0xc ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 1) != 0) {
      uVar1 = DAT_00fd9a;
      DAT_00fd9a = uVar1 | 0x80;
      uVar1 = DAT_00fdf0;
      DAT_00fdf0 = uVar1 & 0xbfff;
    }
    bVar2 = DAT_00e0f3;
    bVar8 = DAT_00e0f3;
    bVar3 = DAT_00e0f6;
    if (bVar8 != (byte)~bVar3) {
      uVar1 = DAT_00fd9a;
      DAT_00fd9a = uVar1 | 0x80;
      uVar1 = DAT_00fdf0;
      DAT_00fdf0 = uVar1 & 0xbfff;
    }
    uVar1 = DAT_00fd6e;
    if ((uVar1 & 8) == 0) {
      if (bVar2 == 0) {
        bVar8 = 0;
        bVar7 = bVar2;
      }
      else {
        uVar5 = DAT_00e4a8;
        bVar8 = (byte)((ushort)uVar5 >> 8);
        bVar7 = bVar2 - 1;
      }
    }
    else {
      uVar1 = DAT_00fd2c;
      if ((uVar1 & 0x800) == 0) {
        uVar1 = DAT_00fd1e;
        if (((((uVar1 & 0x10) == 0) && (uVar1 = DAT_00c946, (uVar1 & 8) == 0)) &&
            (uVar1 = DAT_00fd1c, (uVar1 & 0x4000) == 0)) &&
           (((uVar1 = DAT_00c948, (uVar1 & 0x80) == 0 && (bVar2 = DAT_00e382, DAT_003f5e <= bVar2))
            && (bVar2 = DAT_00e013, DAT_003f24 <= bVar2)))) {
          FUN_094046((short)&DAT_00e0f4,(short)&DAT_00e0f7);
        }
        else {
          FUN_094002((short)&DAT_00e0f4,(short)&DAT_00e0f7,DAT_003f03,DAT_003f12);
          uVar5 = PSW;
        }
        uVar5 = DAT_00e4a8;
        bVar8 = (byte)((ushort)uVar5 >> 8);
      }
      else {
        bVar8 = 0;
        bVar7 = bVar2;
      }
    }
    DAT_00e0f2 = bVar8;
    DAT_00e0f5 = ~bVar8;
    bVar2 = DAT_00e0f2;
    if (bVar8 != bVar2) {
      uVar1 = DAT_00fd9a;
      DAT_00fd9a = uVar1 | 0x80;
      uVar1 = DAT_00fdf0;
      DAT_00fdf0 = uVar1 & 0xbfff;
    }
    DAT_00e0f3 = bVar7;
    DAT_00e0f6 = ~bVar7;
    bVar2 = DAT_00e0f3;
    if (bVar7 != bVar2) {
      uVar1 = DAT_00fd9a;
      DAT_00fd9a = uVar1 | 0x80;
      uVar1 = DAT_00fdf0;
      DAT_00fdf0 = uVar1 & 0xbfff;
    }
    uVar5 = PSW;
    uVar1 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 0x40) != 0) {
      uVar1 = DAT_00fd2c;
      DAT_00fd2c = uVar1 | 0x800;
      uVar1 = DAT_00fd2c;
      DAT_00fd2c = uVar1 & 0xefff;
      uVar1 = DAT_00fd2c;
      if ((uVar1 & 0x800) == 0) {
        uVar1 = DAT_00fd9a;
        DAT_00fd9a = uVar1 | 0x80;
        uVar1 = DAT_00fdf0;
        DAT_00fdf0 = uVar1 & 0xbfff;
      }
    }
  }
  bVar7 = DAT_00e3c6;
  DAT_00e3c6 = bVar7 >> 2;
  return;
}


/* ---- disassembly ----
0942e6  mov [-r0],r9
0942e8  mov [-r0],r7
0942ea  mov [-r0],r6
0942ec  movb RL4,#0xd
0942ee  addb 0xe3c6,RL4
0942f2  jb 0xfd58.0xf,0x0942fa
0942f6  jmpa cc_UC,0x094406
0942fa  LAB_0942fa: jb 0xfd88.0x5,0x094302
0942fe  jmpa cc_UC,0x094406
094302  LAB_094302: movb RL4,0xe0f2
094306  movb RL4,0xe0f2
09430a  movb RL5,0xe0f5
09430e  cplb RL5
094310  cmpb RL4,RL5
094312  jmpr cc_EQ,0x094318
094314  bset 0xfd9a.0x7
094316  bclr 0xfdf0.0xe
094318  LAB_094318: mov r9,#0x0
09431a  bmov r9.0x0,0xfd2c.0xb
09431e  bmovn 0xff10.0x6,0xfd2c.0xc
094322  bcmp 0xfd2c.0xb,0xff10.0x6
094326  jnb 0xff10.0x0,0x09432e
09432a  bset 0xfd9a.0x7
09432c  bclr 0xfdf0.0xe
09432e  LAB_09432e: movb RL6,0xe0f3
094332  movb RL4,0xe0f3
094336  movb RL5,0xe0f6
09433a  cplb RL5
09433c  cmpb RL4,RL5
09433e  jmpr cc_EQ,0x094344
094340  bset 0xfd9a.0x7
094342  bclr 0xfdf0.0xe
094344  LAB_094344: jnb 0xfd6e.0x3,0x0943b2
094348  jb 0xfd2c.0xb,0x0943ae
09434c  movb RL6,0x3f47
094350  jb 0xfd1e.0x4,0x09437c
094354  mov r4,0xc946
094358  jb r4.0x3,0x09437c
09435c  jb 0xfd1c.0xe,0x09437c
094360  mov r5,0xc948
094364  jb r5.0x7,0x09437c
094368  movb RL4,0xe382
09436c  cmpb RL4,0x3f5e
094370  jmpr cc_C,0x09437c
094372  movb RL5,0xe013
094376  cmpb RL5,0x3f24
09437a  jmpr cc_NC,0x094398
09437c  LAB_09437c: mov r12,#0xe0f4
094380  mov r13,#0xe0f7
094384  movbz r14,0x3f03
094388  movbz r15,0x3f12
09438c  calls 0x094002
094390  mov r9,#0x0
094392  bmov r9.0x0,0xff10.0x6
094396  jmpr cc_UC,0x0943a4
094398  LAB_094398: mov r12,#0xe0f4
09439c  mov r13,#0xe0f7
0943a0  calls 0x094046
0943a4  LAB_0943a4: mov r4,0xe4a8
0943a8  shr r4,#0x8
0943aa  movb RL7,RL4
0943ac  jmpr cc_UC,0x0943c4
0943ae  LAB_0943ae: movb RL7,#0x0
0943b0  jmpr cc_UC,0x0943c4
0943b2  LAB_0943b2: cmpb RL6,#0x0
0943b4  jmpr cc_ULE,0x0943c2
0943b6  subb RL6,#0x1
0943b8  mov r4,0xe4a8
0943bc  shr r4,#0x8
0943be  movb RL7,RL4
0943c0  jmpr cc_UC,0x0943c4
0943c2  LAB_0943c2: movb RL7,#0x0
0943c4  LAB_0943c4: movb 0xe0f2,RL7
0943c8  movb RL4,RL7
0943ca  cplb RL4
0943cc  movb 0xe0f5,RL4
0943d0  cmpb RL7,0xe0f2
0943d4  jmpr cc_EQ,0x0943da
0943d6  bset 0xfd9a.0x7
0943d8  bclr 0xfdf0.0xe
0943da  LAB_0943da: movb 0xe0f3,RL6
0943de  movb RL4,RL6
0943e0  cplb RL4
0943e2  movb 0xe0f6,RL4
0943e6  cmpb RL6,0xe0f3
0943ea  jmpr cc_EQ,0x0943f0
0943ec  bset 0xfd9a.0x7
0943ee  bclr 0xfdf0.0xe
0943f0  LAB_0943f0: cmp r9,#0x0
0943f2  bmovn 0xff10.0x6,0xff10.0x3
0943f6  jnb 0xff10.0x6,0x094406
0943fa  bset 0xfd2c.0xb
0943fc  bclr 0xfd2c.0xc
0943fe  jb 0xfd2c.0xb,0x094406
094402  bset 0xfd9a.0x7
094404  bclr 0xfdf0.0xe
094406  LAB_094406: movbz r4,0xe3c6
09440a  shr r4,#0x2
09440c  movb 0xe3c6,RL4
094410  mov r6,[r0+]
094412  mov r7,[r0+]
094414  mov r9,[r0+]
094416  rets
*/
