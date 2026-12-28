// FUN_0d37a6 @ 0d37a6  (56 bytes)

void FUN_0d37a6(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar2 = DAT_00f914;
  DAT_00d284 = uVar2 & 0x3ff;
  uVar3 = FUN_098116(0x789e,uVar2 & 0x3ff);
  DAT_00e312 = uVar3;
  uVar2 = DAT_00fd78;
  if (((uVar2 & 2) == 0) && (cVar1 = DAT_00e321, cVar1 == '\0')) {
    DAT_00e311 = uVar3;
  }
  uVar2 = DAT_00fd30;
  if ((uVar2 & 0x100) != 0) {
    uVar3 = DAT_00e311;
    DAT_00e313 = uVar3;
  }
  return;
}


/* ---- disassembly ----
0d37a6  mov r4,0xf914
0d37aa  and r4,#0x3ff
0d37ae  mov 0xd284,r4
0d37b2  mov r12,#0x789e
0d37b6  mov r13,r4
0d37b8  calls 0x098116
0d37bc  movb 0xe312,RL4
0d37c0  jb 0xfd78.0x1,0x0d37d0
0d37c4  movb RL5,0xe321
0d37c8  cmpb RL5,#0x0
0d37ca  jmpr cc_NE,0x0d37d0
0d37cc  movb 0xe311,RL4
0d37d0  LAB_0d37d0: jnb 0xfd30.0x8,0x0d37dc
0d37d4  movb RL4,0xe311
0d37d8  movb 0xe313,RL4
0d37dc  LAB_0d37dc: rets
*/
