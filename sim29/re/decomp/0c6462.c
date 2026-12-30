// lam_o2_dn_crank_init @ 0c6462  (100 bytes)

/* Crank init (0c4aea): seeds downstream O2 ADC envelopes (0xCEE6..0xCEEE), clears 6-sample slope
   ring 0xCEFA[0..5], arms 100 ms timer 8 (0xF816=1) */

void lam_o2_dn_crank_init(void)

{
  ushort uVar1;
  byte bVar2;
  
  uVar1 = v_lam_o2_flags;
  v_lam_o2_flags = uVar1 & 0xfffe;
  DAT_00cede = 0;
  DAT_00ceea = DAT_0f21a2 << 6;
  DAT_00ceec = DAT_0f21a4 << 6;
  DAT_00cee6 = DAT_0f21a2;
  DAT_00cee8 = DAT_0f21a4;
  DAT_00ceee = DAT_0f21ae;
  DAT_00cf08 = 0;
  DAT_00cf06 = 0;
  DAT_00cef4 = 0;
  DAT_00cef2 = 0;
  DAT_00cef0 = 0;
  bVar2 = 0;
  do {
    (&DAT_00cefa)[bVar2] = 0;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 6);
  DAT_00f816 = 1;
  return;
}


/* ---- disassembly ----
0c6462  mov [-r0],r6
0c6464  bclr 0xfdb0.0x0
0c6466  mov 0xcede,0xff1c
0c646a  mov r4,0x21a2
0c646e  shl r4,#0x6
0c6470  mov 0xceea,r4
0c6474  mov r5,0x21a4
0c6478  shl r5,#0x6
0c647a  mov 0xceec,r5
0c647e  mov r2,0x21a2
0c6482  mov 0xcee6,r2
0c6486  mov r3,0x21a4
0c648a  mov 0xcee8,r3
0c648e  mov r1,0x21ae
0c6492  mov 0xceee,r1
0c6496  movb 0xcf08,0xff1c
0c649a  mov 0xcf06,0xff1c
0c649e  mov 0xcef4,0xff1c
0c64a2  mov 0xcef2,0xff1c
0c64a6  mov 0xcef0,0xff1c
0c64aa  movb RL6,#0x0
0c64ac  LAB_0c64ac: mov r4,#0x0
0c64ae  movbz r5,RL6
0c64b0  shl r5,#0x1
0c64b2  mov [r5+#0xcefa],r4
0c64b6  addb RL6,#0x1
0c64b8  cmpb RL6,#0x5
0c64ba  jmpr cc_ULE,0x0c64ac
0c64bc  mov r4,#0x1
0c64be  mov 0xf816,r4
0c64c2  mov r6,[r0+]
0c64c4  rets
*/
