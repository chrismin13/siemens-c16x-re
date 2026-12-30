// kwp_did_1631_o2_htr @ 0a2eba  (32 bytes)

/* KWP $22 DID 0x1631 getter (table 0x91444[103]): packs upstream O2 heater active (v_lam_htr1_state
   0xD03A!=0 -> bit0) & downstream O2 heater active (v_lam_htr2_state 0xCF52!=0 -> bit1) */

undefined2 kwp_did_1631_o2_htr(void)

{
  short sVar1;
  byte bVar2;
  
  sVar1 = v_lam_htr1_state;
  bVar2 = sVar1 != 0;
  sVar1 = v_lam_htr2_state;
  if (sVar1 != 0) {
    bVar2 = bVar2 | 2;
  }
  return CONCAT11((char)((ushort)sVar1 >> 8),bVar2);
}


/* ---- disassembly ----
0a2eba  mov [-r0],r6
0a2ebc  mov r4,0xd03a
0a2ec0  cmp r4,#0x0
0a2ec2  jmpr cc_NE,0x0a2ec8
0a2ec4  movb RL6,#0x0
0a2ec6  jmpr cc_UC,0x0a2eca
0a2ec8  LAB_0a2ec8: movb RL6,#0x1
0a2eca  LAB_0a2eca: mov r4,0xcf52
0a2ece  cmp r4,#0x0
0a2ed0  jmpr cc_EQ,0x0a2ed4
0a2ed2  orb RL6,#0x2
0a2ed4  LAB_0a2ed4: movb RL4,RL6
0a2ed6  mov r6,[r0+]
0a2ed8  rets
*/
