// diag_ae_cpid21 @ 0b9570  (90 bytes)

/* Tester $AE 21/01,02,04,08: spark test of the coil of cylinder 1, 2, 3, 4: one 1.7 ms coil pulse a
   second (0db33a). Engine stopped only, otherwise E3 and all tests end. Stores nothing */

void diag_ae_cpid21(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00d0f8;
  uVar1 = DAT_00d0f6;
  (&DAT_00c8ea)[*(byte *)((uint3)((ushort)DAT_00c739 * 10) + 0x91798)] = DAT_00c73a;
  if (DAT_00c736 == '\a') {
    DAT_00d352 = DAT_00d352 | uVar1;
    DAT_00d354 = DAT_00d354 | uVar2;
  }
  else {
    if (DAT_00c736 != '\0') {
      v_diag_nrc = 0x31;
      diag_devctl_stop_all();
      return;
    }
    DAT_00d352 = DAT_00d352 & ~uVar1;
    DAT_00d354 = DAT_00d354 & ~uVar2;
  }
  diag_devctl_ign_test();
  return;
}


/* ---- disassembly ----
0b9570  mov r12,0xd0f6
0b9574  mov r13,0xd0f8
0b9578  movb RL1,0xc73a
0b957c  movbz r14,0xc739
0b9580  mov r15,r14
0b9582  shl r15,#0x2
0b9584  add r15,r14
0b9586  shl r15,#0x1
0b9588  movb RL2,[r15+#0x9798]
0b958c  movbz r14,RL2
0b958e  movb [r14+#0xc8ea],RL1
0b9592  movb RL1,0xc736
0b9596  cmpb RL1,#0x7
0b9598  jmpr cc_NE,0x0b95a4
0b959a  or 0xd352,r12
0b959e  or 0xd354,r13
0b95a2  jmpr cc_UC,0x0b95b6
0b95a4  LAB_0b95a4: movb RL1,0xc736
0b95a8  jmpr cc_NE,0x0b95bc
0b95aa  cpl r12
0b95ac  cpl r13
0b95ae  and 0xd352,r12
0b95b2  and 0xd354,r13
0b95b6  LAB_0b95b6: calls 0x0db33a
0b95ba  rets
0b95bc  LAB_0b95bc: movb RL1,#0x31
0b95c0  movb 0xf435,RL1
0b95c4  calls 0x0b908a
0b95c8  rets
*/
