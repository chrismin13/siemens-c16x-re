// obd_m06_rdy_ccm @ 0be088  (74 bytes)

/* Mode $06 readiness check: tests 0xF688 bit 10 / bit 14 (Comprehensive Component Monitor) [unused]
    */

undefined2 obd_m06_rdy_ccm(void)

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
    if ((uVar1 & 0x400) == 0x400) {
      uVar1 = v_obd_rdy_lo;
      if ((uVar1 & 0x4000) == 0x4000) {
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
0be088  mov [-r0],r6
0be08a  calls 0x0afa92
0be08e  movb RL6,RL4
0be090  cmpb RL6,#0x1
0be092  jmpr cc_NE,0x0be098
0be094  movb RL4,#0x3
0be096  jmpr cc_UC,0x0be0ce
0be098  LAB_0be098: mov r4,0xf688
0be09c  mov r5,0xf68a
0be0a0  and r4,#0x400
0be0a4  and r5,#0x0
0be0a6  sub r4,#0x400
0be0aa  subc r5,#0x0
0be0ac  jmpr cc_NE,0x0be0cc
0be0ae  mov r4,0xf688
0be0b2  mov r5,0xf68a
0be0b6  and r4,#0x4000
0be0ba  and r5,#0x0
0be0bc  sub r4,#0x4000
0be0c0  subc r5,#0x0
0be0c2  jmpr cc_NE,0x0be0c8
0be0c4  movb RL4,#0x1
0be0c6  jmpr cc_UC,0x0be0ce
0be0c8  LAB_0be0c8: movb RL4,#0x0
0be0ca  jmpr cc_UC,0x0be0ce
0be0cc  LAB_0be0cc: movb RL4,#0x2
0be0ce  LAB_0be0ce: mov r6,[r0+]
0be0d0  rets
*/
