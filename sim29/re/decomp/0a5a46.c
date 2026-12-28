// FUN_0a5a46 @ 0a5a46  (200 bytes)

void FUN_0a5a46(void)

{
  byte bVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  ushort uVar4;
  
  uVar4 = DAT_00d1ac;
  if (uVar4 < 0x9ec) {
    uVar4 = DAT_00d1ac;
    uVar3 = FUN_098fac(uVar4 / 10);
  }
  else {
    uVar3 = 0xfe;
  }
  DAT_00c938 = uVar3;
  uVar4 = DAT_00fd86;
  if ((uVar4 & 8) == 0) {
    bVar1 = DAT_00e382;
    uVar4 = ((ushort)bVar1 * 0x33) / 0x32;
    if (0xfd < uVar4) {
      uVar4 = 0xfe;
    }
  }
  else {
    uVar4 = 0xff;
  }
  DAT_00c939 = (char)uVar4;
  uVar4 = DAT_00e428;
  if (uVar4 < 1000) {
    uVar2 = DAT_00e428;
    uVar3 = FUN_0df670();
  }
  else {
    uVar3 = 0xfe;
  }
  DAT_00c93a = uVar3;
  uVar4 = DAT_00c296;
  if (uVar4 < 0x9f8) {
    uVar3 = 0;
  }
  else {
    uVar4 = DAT_00c296;
    uVar3 = FUN_099064(uVar4 >> 8,10);
  }
  DAT_00c93b = uVar3;
  return;
}


/* ---- disassembly ----
0a5a46  mov [-r0],r9
0a5a48  mov [-r0],r6
0a5a4a  mov r4,0xd1ac
0a5a4e  cmp r4,#0x9ec
0a5a52  jmpr cc_C,0x0a5a5a
0a5a54  movb RL6,#0xfe
0a5a58  jmpr cc_UC,0x0a5a70
0a5a5a  LAB_0a5a5a: mov r12,0xd1ac
0a5a5e  mov r4,#0xa
0a5a60  mov 0xfe0e,r12
0a5a64  divu r4
0a5a66  mov r12,0xfe0e
0a5a6a  calls 0x098fac
0a5a6e  movb RL6,RL4
0a5a70  LAB_0a5a70: movb RL4,RL6
0a5a72  movb 0xc938,RL4
0a5a76  jnb 0xfd86.0x3,0x0a5a80
0a5a7a  movb RL6,#0xff
0a5a7e  jmpr cc_UC,0x0a5aaa
0a5a80  LAB_0a5a80: movbz r9,0xe382
0a5a84  mov r4,#0x33
0a5a88  mulu r9,r4
0a5a8a  mov r9,0xfe0e
0a5a8e  mov r4,#0x32
0a5a92  mov 0xfe0e,r9
0a5a96  divu r4
0a5a98  mov r9,0xfe0e
0a5a9c  cmp r9,#0xfe
0a5aa0  jmpr cc_C,0x0a5aa8
0a5aa2  movb RL6,#0xfe
0a5aa6  jmpr cc_UC,0x0a5aaa
0a5aa8  LAB_0a5aa8: mov r6,r9
0a5aaa  LAB_0a5aaa: movb RL4,RL6
0a5aac  movb 0xc939,RL4
0a5ab0  mov r4,0xe428
0a5ab4  cmp r4,#0x3e8
0a5ab8  jmpr cc_C,0x0a5ac0
0a5aba  movb RL6,#0xfe
0a5abe  jmpr cc_UC,0x0a5ade
0a5ac0  LAB_0a5ac0: mov r4,0xe428
0a5ac4  mov r2,#0x7f
0a5ac8  mulu r4,r2
0a5aca  mov r5,0xfe0c
0a5ace  mov r4,0xfe0e
0a5ad2  mov r10,#0x1f4
0a5ad6  mov r11,#0x0
0a5ad8  calls 0x0df670
0a5adc  movb RL6,RL4
0a5ade  LAB_0a5ade: movb RL4,RL6
0a5ae0  movb 0xc93a,RL4
0a5ae4  mov r4,0xc296
0a5ae8  cmp r4,#0x9f7
0a5aec  jmpr cc_UGT,0x0a5af2
0a5aee  movb RL6,#0x0
0a5af0  jmpr cc_UC,0x0a5b02
0a5af2  LAB_0a5af2: mov r4,0xc296
0a5af6  shr r4,#0x8
0a5af8  movbz r12,RL4
0a5afa  mov r13,#0xa
0a5afc  calls 0x099064
0a5b00  movb RL6,RL4
0a5b02  LAB_0a5b02: movb RL4,RL6
0a5b04  movb 0xc93b,RL4
0a5b08  mov r6,[r0+]
0a5b0a  mov r9,[r0+]
0a5b0c  rets
*/
