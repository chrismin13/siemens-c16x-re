// obd_nrc_latch @ 0bf2b8  (34 bytes)

/* Latches first negative response code (NRC=R12, SID=R13) into 0xE1C3/0xE1C4 with flag 0xE1C1=1 */

void obd_nrc_latch(undefined1 param_1,undefined1 param_2)

{
  char cVar1;
  
  DAT_00e1c1 = 1;
  cVar1 = DAT_00e1b7;
  if (cVar1 == '\0') {
    DAT_00e1c4 = param_2;
    DAT_00e1c3 = param_1;
    DAT_00e1b7 = 1;
  }
  return;
}


/* ---- disassembly ----
0bf2b8  movb RL4,#0x1
0bf2ba  movb 0xe1c1,RL4
0bf2be  movb RL5,0xe1b7
0bf2c2  cmpb RL5,#0x0
0bf2c4  jmpr cc_NE,0x0bf2d8
0bf2c6  mov r3,r13
0bf2c8  movb 0xe1c4,RL3
0bf2cc  mov r2,r12
0bf2ce  movb 0xe1c3,RL2
0bf2d2  movb RL1,#0x1
0bf2d4  movb 0xe1b7,RL1
0bf2d8  LAB_0bf2d8: rets
*/
