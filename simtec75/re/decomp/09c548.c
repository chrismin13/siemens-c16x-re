// can2_buf_reset @ 09c548  (64 bytes)

/* Marks all CAN2 buffers as free (status 3 in byte 11 of each 12-byte record: 16 at 0xFA04, 12 at
   0xFAC4, 1 at 0xFB54) */

void can2_buf_reset(void)

{
  short sVar1;
  short sVar2;
  
  sVar1 = -0x5fc;
  sVar2 = 0x10;
  do {
    *(undefined1 *)((uint3)(sVar1 + 0xbU & 0x3fff) + 0x70000) = 3;
    sVar1 = sVar1 + 0xc;
    sVar2 = sVar2 + -1;
  } while (sVar2 != 0);
  sVar1 = -0x53c;
  sVar2 = 0xc;
  do {
    *(undefined1 *)((uint3)(sVar1 + 0xbU & 0x3fff) + 0x70000) = 3;
    sVar1 = sVar1 + 0xc;
    sVar2 = sVar2 + -1;
  } while (sVar2 != 0);
  sVar1 = -0x4ac;
  sVar2 = 1;
  do {
    *(undefined1 *)((uint3)(sVar1 + 0xbU & 0x3fff) + 0x70000) = 3;
    sVar1 = sVar1 + 0xc;
    sVar2 = sVar2 + -1;
  } while (sVar2 != 0);
  return;
}


/* ---- disassembly ----
09c548  mov r12,#0xfa04
09c54c  mov r13,#0x10
09c550  LAB_09c550: movb RL1,#0x3
09c552  movb [r12+#0xb],RL1
09c556  add r12,#0xc
09c55a  sub r13,#0x1
09c55c  jmpr cc_NE,0x09c550
09c55e  mov r12,#0xfac4
09c562  mov r13,#0xc
09c564  LAB_09c564: movb RL1,#0x3
09c566  movb [r12+#0xb],RL1
09c56a  add r12,#0xc
09c56e  sub r13,#0x1
09c570  jmpr cc_NE,0x09c564
09c572  mov r12,#0xfb54
09c576  mov r13,#0x1
09c578  LAB_09c578: movb RL1,#0x3
09c57a  movb [r12+#0xb],RL1
09c57e  add r12,#0xc
09c582  sub r13,#0x1
09c584  jmpr cc_NE,0x09c578
09c586  rets
*/
