// diag_rx_func_101 @ 0ad51e  (144 bytes)

/* Receives requests to all control units on CAN 0x101 (message 7, id at 0x93190). The one-byte
   "tester present" 3E restarts the 5 s tester timer F604 while a session runs (FD02.10) and gets no
   answer; anything else goes to 0ad5cc as if sent to this ECU (FD02.4 = 0) */

void diag_rx_func_101(void)

{
  ushort uVar1;
  bool bVar2;
  bool bVar3;
  char cVar4;
  ushort uVar5;
  short sVar6;
  
  DAT_00fd02 = DAT_00fd02 & 0xffef;
  uVar5 = 0;
  cVar4 = '\0';
  bVar2 = false;
  sVar6 = 0;
  do {
    uVar1 = sVar6 * 10;
    if (*(char *)((uint3)(uVar1 - 0xbe0 & 0x3fff) + 0x70000) == '\x01') {
      cVar4 = *(char *)((uint3)uVar1 + 0xf419);
      uVar5 = (ushort)(byte)(&DAT_00f418)[uVar1];
      DAT_00f416 = DAT_00f416 + -1;
      *(undefined1 *)((uint3)(uVar1 - 0xbe0 & 0x3fff) + 0x70000) = 0;
      bVar2 = true;
      break;
    }
    bVar3 = sVar6 < 0;
    sVar6 = sVar6 + 1;
  } while (bVar3);
  bVar3 = false;
  if (!bVar2) {
    uVar5 = DAT_00f410;
    if (0xff < DAT_00f410) {
      uVar5 = 0xff;
    }
    cVar4 = *(char *)((uint3)(DAT_00f40a - uVar5 & 0x3fff) + 0x70000);
  }
  if (cVar4 == '>') {
    if ((uVar5 == 1) && ((DAT_00fd02 & 0x400) != 0)) {
      DAT_00f604 = DAT_00f42e;
    }
    if (!bVar2) {
      bVar3 = true;
    }
  }
  if (bVar3) {
    DAT_00f40a = DAT_00f40a - uVar5;
    DAT_00f410 = 0;
    v_isotp_txstate = 0;
    return;
  }
  if (!bVar2) {
    diag_rx_indication();
  }
  return;
}


/* ---- disassembly ----
0ad51e  bclr 0xfd02.0x4
0ad520  mov r12,#0x0
0ad522  movb RL2,#0x0
0ad524  movb RL1,#0x0
0ad526  mov r13,#0x0
0ad528  LAB_0ad528: mov r15,#0xf420
0ad52c  mov r14,r13
0ad52e  shl r14,#0x2
0ad530  add r14,r13
0ad532  shl r14,#0x1
0ad534  add r15,r14
0ad536  movb RL3,[r15]
0ad538  cmpb RL3,#0x1
0ad53a  jmpr cc_NE,0x0ad552
0ad53c  movb RL2,[r14+#0xf419]
0ad540  movb RL1,[r14+#0xf418]
0ad544  movbz r12,RL1
0ad546  add 0xf416,0xff1e
0ad54a  movb RL1,#0x0
0ad54c  movb [r15],RL1
0ad54e  movb RL1,#0x2
0ad550  jmpr cc_UC,0x0ad556
0ad552  LAB_0ad552: cmpi1 r13,#0x0
0ad554  jmpr cc_SLT,0x0ad528
0ad556  LAB_0ad556: jb r1.0x1,0x0ad570
0ad55a  mov r12,0xf410
0ad55e  cmp r12,#0xff
0ad562  jmpr cc_ULE,0x0ad568
0ad564  mov r12,#0xff
0ad568  LAB_0ad568: mov r13,0xf40a
0ad56c  sub r13,r12
0ad56e  movb RL2,[r13]
0ad570  LAB_0ad570: cmpb RL2,#0x3e
0ad574  jmpr cc_NE,0x0ad58c
0ad576  cmp r12,#0x1
0ad578  jmpr cc_NE,0x0ad586
0ad57a  jnb 0xfd02.0xa,0x0ad586
0ad57e  mov r13,0xf42e
0ad582  mov 0xf604,r13
0ad586  LAB_0ad586: jb r1.0x1,0x0ad58c
0ad58a  bset r1.0x0
0ad58c  LAB_0ad58c: jnb r1.0x0,0x0ad5a4
0ad590  mov r13,0xf40a
0ad594  sub r13,r12
0ad596  mov 0xf40a,r13
0ad59a  mov 0xf410,0xff1c
0ad59e  mov 0xf3fa,0xff1c
0ad5a2  rets
0ad5a4  LAB_0ad5a4: jb r1.0x1,0x0ad5ac
0ad5a8  calls 0x0ad5cc
0ad5ac  LAB_0ad5ac: rets
*/
