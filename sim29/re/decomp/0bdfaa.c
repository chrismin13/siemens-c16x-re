// obd_m06_rdy_egr_vvt @ 0bdfaa  (74 bytes)

/* Mode $06 readiness check: tests 0xF68A bit 7 / 0xF688 bit 7 (EGR/VVT System) [unused] */

undefined2 obd_m06_rdy_egr_vvt(void)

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
    if ((uVar1 & 0x80) == 0x80) {
      uVar1 = v_obd_rdy_lo;
      if ((uVar1 & 0x80) == 0x80) {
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
0bdfaa  mov [-r0],r6
0bdfac  calls 0x0afa92
0bdfb0  movb RL6,RL4
0bdfb2  cmpb RL6,#0x1
0bdfb4  jmpr cc_NE,0x0bdfba
0bdfb6  movb RL4,#0x3
0bdfb8  jmpr cc_UC,0x0bdff0
0bdfba  LAB_0bdfba: mov r4,0xf688
0bdfbe  mov r5,0xf68a
0bdfc2  and r4,#0x0
0bdfc4  and r5,#0x80
0bdfc8  sub r4,#0x0
0bdfca  subc r5,#0x80
0bdfce  jmpr cc_NE,0x0bdfee
0bdfd0  mov r4,0xf688
0bdfd4  mov r5,0xf68a
0bdfd8  and r4,#0x80
0bdfdc  and r5,#0x0
0bdfde  sub r4,#0x80
0bdfe2  subc r5,#0x0
0bdfe4  jmpr cc_NE,0x0bdfea
0bdfe6  movb RL4,#0x1
0bdfe8  jmpr cc_UC,0x0bdff0
0bdfea  LAB_0bdfea: movb RL4,#0x0
0bdfec  jmpr cc_UC,0x0bdff0
0bdfee  LAB_0bdfee: movb RL4,#0x2
0bdff0  LAB_0bdff0: mov r6,[r0+]
0bdff2  rets
*/
