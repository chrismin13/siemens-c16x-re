// obd_pid01_mil_dtc_cnt @ 0bda94  (52 bytes)

/* OBD-II Mode $01 PID $01 byte A: stored DTC count (clamped 0x7F) | 0x80 if MIL active (0xC3D3==1
   or 2) */

byte obd_pid01_mil_dtc_cnt(void)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar2 = obd_dtc_count_filtered(0x440,1);
  DAT_00e1b1 = uVar2;
  bVar3 = v_obd_dtc_cnt_last;
  if (0x7f < v_obd_dtc_cnt_last) {
    bVar3 = 0x7f;
  }
  cVar1 = v_obd_mil_req;
  if ((cVar1 == '\x01') || (cVar1 == '\x02')) {
    bVar3 = bVar3 | 0x80;
  }
  return bVar3;
}


/* ---- disassembly ----
0bda94  mov [-r0],r6
0bda96  mov r12,#0x440
0bda9a  mov r13,#0x1
0bda9c  calls 0x0af596
0bdaa0  movb 0xe1b1,RL4
0bdaa4  movb RL6,0xf3ea
0bdaa8  cmpb RL6,#0x7f
0bdaac  jmpr cc_ULE,0x0bdab2
0bdaae  movb RL6,#0x7f
0bdab2  LAB_0bdab2: movb RL4,0xc3d3
0bdab6  cmpb RL4,#0x1
0bdab8  jmpr cc_EQ,0x0bdabe
0bdaba  cmpb RL4,#0x2
0bdabc  jmpr cc_NE,0x0bdac2
0bdabe  LAB_0bdabe: orb RL6,#0x80
0bdac2  LAB_0bdac2: movb RL4,RL6
0bdac4  mov r6,[r0+]
0bdac6  rets
*/
