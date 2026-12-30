// io_isr_cc7_rpm_out @ 0ef520  (32 bytes)

/* vec 0x17 CC7IC (P2.7, bank 0xFC5A): tachometer square-wave output on P2.7 (CC7+=9 mod 72 = 2
   periods/rev on 36-1 wheel) */

void io_isr_cc7_rpm_out(void)

{
  short sVar1;
  undefined1 *puVar2;
  
  sVar1 = CC7;
  puVar2 = (undefined1 *)(sVar1 + 9);
  if (0x47 < puVar2) {
    puVar2 = (undefined1 *)(sVar1 + -0x3f);
  }
  CC7 = puVar2;
  return;
}


/* ---- disassembly ----
0ef520  scxt 0xfe10,#0xfc5a
0ef524  nop
0ef526  mov r0,0xfe8e
0ef52a  add r0,#0x9
0ef52e  cmp r0,#0x48
0ef532  jmpr cc_C,0x0ef538
0ef534  sub r0,#0x48
0ef538  LAB_0ef538: mov 0xfe8e,r0
0ef53c  pop 0xfe10
0ef53e  reti
*/
