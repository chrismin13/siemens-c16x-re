// io_cc17_buf_clear @ 0e8ad6  (36 bytes)

/* Fills 8 x 32-bit capture ring buffer 0xF744..0xF763 with 0xFFFFFFFF */

void io_cc17_buf_clear(void)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    (&v_vss_period_ring)[(uint3)bVar1 * 2] = 0xffff;
    (&DAT_00f746)[(uint3)bVar1 * 2] = 0xffff;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 8);
  return;
}


/* ---- disassembly ----
0e8ad6  mov [-r0],r6
0e8ad8  movb RL6,#0x0
0e8ada  LAB_0e8ada: mov r4,#0xffff
0e8ade  mov r5,#0xffff
0e8ae2  movbz r2,RL6
0e8ae4  shl r2,#0x2
0e8ae6  mov [r2+#0xf744],r4
0e8aea  mov [r2+#0xf746],r5
0e8aee  addb RL6,#0x1
0e8af0  cmpb RL6,#0x8
0e8af4  jmpr cc_C,0x0e8ada
0e8af6  mov r6,[r0+]
0e8af8  rets
*/
