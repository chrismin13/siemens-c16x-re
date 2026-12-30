// obd_m06_rdy_misfire @ 0bdff4  (74 bytes)

/* Mode $06 readiness check: tests 0xF688 bit 8 / bit 12 (Misfire Monitor) [unused] */

undefined2 obd_m06_rdy_misfire(void)

{
  ushort uVar1;
  char cVar2;
  undefined2 uVar3;
  
  cVar2 = obd_readiness_compute();
  if (cVar2 == '\x01') {
    uVar3 = 3;
  }
  else {
    uVar1 = v_obd_rdy_lo;
    if ((uVar1 & 0x100) == 0x100) {
      uVar1 = v_obd_rdy_lo;
      if ((uVar1 & 0x1000) == 0x1000) {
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
0bdff4  mov [-r0],r6
0bdff6  calls 0x0afa92
0bdffa  movb RL6,RL4
0bdffc  cmpb RL6,#0x1
0bdffe  jmpr cc_NE,0x0be004
0be000  movb RL4,#0x3
0be002  jmpr cc_UC,0x0be03a
0be004  LAB_0be004: mov r4,0xf688
0be008  mov r5,0xf68a
0be00c  and r4,#0x100
0be010  and r5,#0x0
0be012  sub r4,#0x100
0be016  subc r5,#0x0
0be018  jmpr cc_NE,0x0be038
0be01a  mov r4,0xf688
0be01e  mov r5,0xf68a
0be022  and r4,#0x1000
0be026  and r5,#0x0
0be028  sub r4,#0x1000
0be02c  subc r5,#0x0
0be02e  jmpr cc_NE,0x0be034
0be030  movb RL4,#0x1
0be032  jmpr cc_UC,0x0be03a
0be034  LAB_0be034: movb RL4,#0x0
0be036  jmpr cc_UC,0x0be03a
0be038  LAB_0be038: movb RL4,#0x2
0be03a  LAB_0be03a: mov r6,[r0+]
0be03c  rets
*/
