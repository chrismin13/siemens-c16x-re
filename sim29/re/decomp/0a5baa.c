// FUN_0a5baa @ 0a5baa  (232 bytes)

void FUN_0a5baa(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  
  DAT_00c938 = 0;
  uVar7 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar7 = PSW;
  cVar5 = DAT_001880;
  if ((uVar7 & 0x40) == 0) {
    cVar5 = DAT_001881;
  }
  bVar6 = DAT_00c938;
  DAT_00c938 = bVar6 | cVar5 << 6;
  uVar7 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar7 = PSW;
  bVar6 = DAT_00188a;
  if ((uVar7 & 0x40) == 0) {
    bVar6 = DAT_00188b;
  }
  bVar1 = DAT_00c938;
  DAT_00c938 = bVar1 | bVar6 & 0xf;
  uVar7 = DAT_00e4f8;
  uVar7 = (ushort)((uint)uVar7 * 100) >> 10 | (short)((uint)uVar7 * 100 >> 0x10) << 6;
  if (0x5dc < uVar7) {
    uVar7 = 0x5dc;
  }
  DAT_00c939 = (char)(uVar7 >> 8);
  DAT_00c93a = (char)uVar7;
  DAT_00c93b = 0;
  DAT_00c93c = 0;
  DAT_00c93d = 100;
  uVar7 = DAT_00e4f2;
  if (uVar7 < 0x3744) {
    DAT_00e0aa = 0xfe;
  }
  else {
    uVar3 = DAT_00e4f2;
    uVar7 = FUN_0df60a();
    if (uVar7 < 0x65) {
      DAT_00e0aa = 0;
    }
    else {
      DAT_00e0aa = (char)uVar7 + -100;
    }
  }
  uVar2 = DAT_00e0aa;
  DAT_00c93e = uVar2;
  uVar2 = DAT_00e0aa;
  DAT_00c93f = uVar2;
  return;
}


/* ---- disassembly ----
0a5baa  mov [-r0],r6
0a5bac  movb 0xc938,0xff1c
0a5bb0  movbz r4,0xe38b
0a5bb4  and r4,#0x1
0a5bb6  cmp r4,#0x0
0a5bb8  bmovn 0xff10.0x6,0xff10.0x3
0a5bbc  jnb 0xff10.0x6,0x0a5bc6
0a5bc0  movb RL6,0x1880
0a5bc4  jmpr cc_UC,0x0a5bca
0a5bc6  LAB_0a5bc6: movb RL6,0x1881
0a5bca  LAB_0a5bca: movbz r4,RL6
0a5bcc  shl r4,#0x6
0a5bce  orb 0xc938,RL4
0a5bd2  movbz r4,0xe38a
0a5bd6  and r4,#0x2
0a5bd8  cmp r4,#0x0
0a5bda  bmovn 0xff10.0x6,0xff10.0x3
0a5bde  jnb 0xff10.0x6,0x0a5be8
0a5be2  movb RL6,0x188a
0a5be6  jmpr cc_UC,0x0a5bec
0a5be8  LAB_0a5be8: movb RL6,0x188b
0a5bec  LAB_0a5bec: movb RL4,#0xf
0a5bee  andb RL4,RL6
0a5bf0  orb 0xc938,RL4
0a5bf4  mov r4,0xe4f8
0a5bf8  mov r2,#0x64
0a5bfc  mulu r4,r2
0a5bfe  mov r5,0xfe0c
0a5c02  mov r4,0xfe0e
0a5c06  mov r2,r5
0a5c08  shr r4,#0xa
0a5c0a  shr r5,#0xa
0a5c0c  shl r2,#0x6
0a5c0e  or r4,r2
0a5c10  mov r12,r4
0a5c12  cmp r12,#0x5dc
0a5c16  jmpr cc_UGT,0x0a5c1c
0a5c18  jmpr cc_UC,0x0a5c1a
0a5c1a  LAB_0a5c1a: jmpr cc_UC,0x0a5c20
0a5c1c  LAB_0a5c1c: mov r12,#0x5dc
0a5c20  LAB_0a5c20: mov r4,r12
0a5c22  shr r4,#0x8
0a5c24  movb 0xc939,RL4
0a5c28  mov r5,r12
0a5c2a  movb 0xc93a,RL5
0a5c2e  movb 0xc93b,0xff1c
0a5c32  movb 0xc93c,0xff1c
0a5c36  movb RL3,#0x64
0a5c3a  movb 0xc93d,RL3
0a5c3e  mov r4,0xe4f2
0a5c42  cmp r4,#0x3743
0a5c46  jmpr cc_ULE,0x0a5c74
0a5c48  mov r4,#0xa257
0a5c4c  mov r5,#0x4c
0a5c50  mov r10,0xe4f2
0a5c54  mov r11,#0x0
0a5c56  calls 0x0df60a
0a5c5a  mov r12,r4
0a5c5c  cmp r12,#0x64
0a5c60  jmpr cc_ULE,0x0a5c6e
0a5c62  mov r4,r12
0a5c64  sub r4,#0x64
0a5c68  movb 0xe0aa,RL4
0a5c6c  jmpr cc_UC,0x0a5c7c
0a5c6e  LAB_0a5c6e: movb 0xe0aa,0xff1c
0a5c72  jmpr cc_UC,0x0a5c7c
0a5c74  LAB_0a5c74: movb RL4,#0xfe
0a5c78  movb 0xe0aa,RL4
0a5c7c  LAB_0a5c7c: movb RL4,0xe0aa
0a5c80  movb 0xc93e,RL4
0a5c84  movb RL6,0xe0aa
0a5c88  movb RL5,RL6
0a5c8a  movb 0xc93f,RL5
0a5c8e  mov r6,[r0+]
0a5c90  rets
*/
