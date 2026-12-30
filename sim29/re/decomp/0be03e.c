// obd_m06_rdy_fuel @ 0be03e  (74 bytes)

/* Mode $06 readiness check: tests 0xF688 bit 9 / bit 13 (Fuel System Monitor) [unused] */

undefined2 obd_m06_rdy_fuel(void)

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
    if ((uVar1 & 0x200) == 0x200) {
      uVar1 = v_obd_rdy_lo;
      if ((uVar1 & 0x2000) == 0x2000) {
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
0be03e  mov [-r0],r6
0be040  calls 0x0afa92
0be044  movb RL6,RL4
0be046  cmpb RL6,#0x1
0be048  jmpr cc_NE,0x0be04e
0be04a  movb RL4,#0x3
0be04c  jmpr cc_UC,0x0be084
0be04e  LAB_0be04e: mov r4,0xf688
0be052  mov r5,0xf68a
0be056  and r4,#0x200
0be05a  and r5,#0x0
0be05c  sub r4,#0x200
0be060  subc r5,#0x0
0be062  jmpr cc_NE,0x0be082
0be064  mov r4,0xf688
0be068  mov r5,0xf68a
0be06c  and r4,#0x2000
0be070  and r5,#0x0
0be072  sub r4,#0x2000
0be076  subc r5,#0x0
0be078  jmpr cc_NE,0x0be07e
0be07a  movb RL4,#0x1
0be07c  jmpr cc_UC,0x0be084
0be07e  LAB_0be07e: movb RL4,#0x0
0be080  jmpr cc_UC,0x0be084
0be082  LAB_0be082: movb RL4,#0x2
0be084  LAB_0be084: mov r6,[r0+]
0be086  rets
*/
