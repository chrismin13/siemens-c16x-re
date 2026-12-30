// obd_m06_rdy_secair @ 0bdc8a  (74 bytes)

/* Mode $06 readiness check: tests 0xF68A bit 3 (Secondary Air System) [unused] */

undefined2 obd_m06_rdy_secair(void)

{
  ushort uVar1;
  char cVar2;
  undefined2 uVar3;
  
  cVar2 = obd_readiness_compute();
  if (cVar2 == '\x01') {
    uVar3 = 3;
  }
  else {
    uVar1 = v_obd_rdy_hi;
    if ((uVar1 & 8) == 8) {
      uVar1 = v_obd_rdy_lo;
      if ((uVar1 & 8) == 8) {
        uVar3 = 1;
      }
      else {
        uVar3 = 0;
      }
    }
    else {
      uVar3 = 2;
    }
  }
  return uVar3;
}


/* ---- disassembly ----
0bdc8a  mov [-r0],r6
0bdc8c  calls 0x0afa92
0bdc90  movb RL6,RL4
0bdc92  cmpb RL6,#0x1
0bdc94  jmpr cc_NE,0x0bdc9a
0bdc96  movb RL4,#0x3
0bdc98  jmpr cc_UC,0x0bdcd0
0bdc9a  LAB_0bdc9a: mov r4,0xf688
0bdc9e  mov r5,0xf68a
0bdca2  and r4,#0x0
0bdca4  and r5,#0x8
0bdca8  sub r4,#0x0
0bdcaa  subc r5,#0x8
0bdcae  jmpr cc_NE,0x0bdcce
0bdcb0  mov r4,0xf688
0bdcb4  mov r5,0xf68a
0bdcb8  and r4,#0x8
0bdcbc  and r5,#0x0
0bdcbe  sub r4,#0x8
0bdcc2  subc r5,#0x0
0bdcc4  jmpr cc_NE,0x0bdcca
0bdcc6  movb RL4,#0x1
0bdcc8  jmpr cc_UC,0x0bdcd0
0bdcca  LAB_0bdcca: movb RL4,#0x0
0bdccc  jmpr cc_UC,0x0bdcd0
0bdcce  LAB_0bdcce: movb RL4,#0x2
0bdcd0  LAB_0bdcd0: mov r6,[r0+]
0bdcd2  rets
*/
