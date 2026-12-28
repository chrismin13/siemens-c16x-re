// diag_3b_did24_tyre @ 0b8594  (56 bytes)

/* Tester write $3B 24, tyre circumference: accepts 155 to 225 cm, puts it in C8B3 with FD48.7, asks
   for a save at key-off (FD16.1) and recalculates the speed factor (0b8628). Other values get NRC
   31. Needs no security (table 0x9150C) */

void diag_3b_did24_tyre(void)

{
  byte bVar1;
  
  bVar1 = *(byte *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000);
  if ((bVar1 < 0x9b) || (0xe1 < bVar1)) {
    v_diag_nrc = 0x31;
  }
  else {
    DAT_00fd16 = DAT_00fd16 | 2;
    v_tyre_circ_cm = bVar1;
  }
  if (v_tyre_circ_cm == 0xff) {
    DAT_00fd48 = DAT_00fd48 & 0xff7f;
  }
  else {
    DAT_00fd48 = DAT_00fd48 | 0x80;
  }
  drv_speed_scaling();
  return;
}


/* ---- disassembly ----
0b8594  mov r12,0xf422
0b8598  movb RL1,[r12]
0b859a  cmpb RL1,#0x9b
0b859e  jmpr cc_C,0x0b85ae
0b85a0  cmpb RL1,#0xe1
0b85a4  jmpr cc_UGT,0x0b85ae
0b85a6  movb 0xc8b3,RL1
0b85aa  bset 0xfd16.0x1
0b85ac  jmpr cc_UC,0x0b85b6
0b85ae  LAB_0b85ae: movb RL1,#0x31
0b85b2  movb 0xf435,RL1
0b85b6  LAB_0b85b6: movb RL1,0xc8b3
0b85ba  cmpb RL1,#0xff
0b85be  jmpr cc_EQ,0x0b85c4
0b85c0  bset 0xfd48.0x7
0b85c2  jmpr cc_UC,0x0b85c6
0b85c4  LAB_0b85c4: bclr 0xfd48.0x7
0b85c6  LAB_0b85c6: calls 0x0b8628
0b85ca  rets
*/
