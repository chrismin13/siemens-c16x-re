// lam_o2_up_crank_init @ 0c752a  (116 bytes)

/* Crank init (0c4aea/0ddd88): seeds upstream O2 ADC envelopes (0xCEB4..0xCEBC), clears switching
   counters & 6-sample slope ring 0xCEC6[0..5] */

void lam_o2_up_crank_init(void)

{
  byte bVar1;
  
  DAT_00e253 = 0;
  DAT_00ceaa = 0;
  DAT_00ceb2 = 0;
  DAT_00ceae = 0;
  DAT_00ceb0 = 0;
  DAT_00ceaf = 0;
  DAT_00ced5 = 0xff;
  DAT_00ceb8 = DAT_0f21b2 << 6;
  DAT_00ceba = DAT_0f21b4 << 6;
  DAT_00ceb4 = DAT_0f21b2;
  DAT_00ceb6 = DAT_0f21b4;
  DAT_00cebc = DAT_0f21ca;
  DAT_00ced4 = 0;
  DAT_00ced2 = 0;
  DAT_00cec2 = 0;
  DAT_00cec0 = 0;
  DAT_00cebe = 0;
  bVar1 = 0;
  do {
    (&DAT_00cec6)[bVar1] = 0;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 6);
  return;
}


/* ---- disassembly ----
0c752a  mov [-r0],r6
0c752c  movb 0xe253,0xff1c
0c7530  mov 0xceaa,0xff1c
0c7534  mov 0xceb2,0xff1c
0c7538  movb 0xceae,0xff1c
0c753c  movb 0xceb0,0xff1c
0c7540  movb 0xceaf,0xff1c
0c7544  movb 0xced5,0xff1e
0c7548  mov r4,0x21b2
0c754c  shl r4,#0x6
0c754e  mov 0xceb8,r4
0c7552  mov r5,0x21b4
0c7556  shl r5,#0x6
0c7558  mov 0xceba,r5
0c755c  mov r2,0x21b2
0c7560  mov 0xceb4,r2
0c7564  mov r3,0x21b4
0c7568  mov 0xceb6,r3
0c756c  mov r1,0x21ca
0c7570  mov 0xcebc,r1
0c7574  movb 0xced4,0xff1c
0c7578  mov 0xced2,0xff1c
0c757c  mov 0xcec2,0xff1c
0c7580  mov 0xcec0,0xff1c
0c7584  mov 0xcebe,0xff1c
0c7588  movb RL6,#0x0
0c758a  LAB_0c758a: mov r4,#0x0
0c758c  movbz r5,RL6
0c758e  shl r5,#0x1
0c7590  mov [r5+#0xcec6],r4
0c7594  addb RL6,#0x1
0c7596  cmpb RL6,#0x5
0c7598  jmpr cc_ULE,0x0c758a
0c759a  mov r6,[r0+]
0c759c  rets
*/
