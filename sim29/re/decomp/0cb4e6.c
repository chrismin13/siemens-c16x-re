// misf_blank_tmr_cb @ 0cb4e6  (52 bytes)

/* 10 ms soft-timer 8 callback (0xF7E2): decrements misfire transient blanking timers 0xE278/0xE279
   every 50 ms (reloads 0xF7E2=5) */

void misf_blank_tmr_cb(void)

{
  char cVar1;
  
  cVar1 = DAT_00e279;
  if (cVar1 != '\0') {
    DAT_00e279 = cVar1 + -1;
  }
  cVar1 = DAT_00e278;
  if (cVar1 != '\0') {
    DAT_00e278 = cVar1 + -1;
  }
  cVar1 = DAT_00e279;
  if ((cVar1 != '\0') || (cVar1 = DAT_00e278, cVar1 != '\0')) {
    DAT_00f7e2 = 5;
  }
  return;
}


/* ---- disassembly ----
0cb4e6  movb RL4,0xe279
0cb4ea  cmpb RL4,#0x0
0cb4ec  jmpr cc_ULE,0x0cb4f4
0cb4ee  subb RL4,#0x1
0cb4f0  movb 0xe279,RL4
0cb4f4  LAB_0cb4f4: movb RL4,0xe278
0cb4f8  cmpb RL4,#0x0
0cb4fa  jmpr cc_EQ,0x0cb502
0cb4fc  subb RL4,#0x1
0cb4fe  movb 0xe278,RL4
0cb502  LAB_0cb502: movb RL4,0xe279
0cb506  cmpb RL4,#0x0
0cb508  jmpr cc_UGT,0x0cb512
0cb50a  movb RL5,0xe278
0cb50e  cmpb RL5,#0x0
0cb510  jmpr cc_ULE,0x0cb518
0cb512  LAB_0cb512: mov r4,#0x5
0cb514  mov 0xf7e2,r4
0cb518  LAB_0cb518: rets
*/
