// misf_peak_clear @ 0cad16  (20 bytes)

/* crank init: zeroes per-cyl peak misfire counts 0xE3D8[4] */

void misf_peak_clear(void)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    (&v_misf_cyl_peak)[bVar1] = 0;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 4);
  return;
}


/* ---- disassembly ----
0cad16  movb RL1,#0x0
0cad18  LAB_0cad18: mov r12,#0x0
0cad1a  movbz r13,RL1
0cad1c  shl r13,#0x1
0cad1e  mov [r13+#0xe3d8],r12
0cad22  addb RL1,#0x1
0cad24  cmpb RL1,#0x4
0cad26  jmpr cc_C,0x0cad18
0cad28  rets
*/
