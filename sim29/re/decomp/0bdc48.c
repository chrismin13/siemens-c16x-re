// obd_m06_rdy_evap @ 0bdc48  (66 bytes)

/* Mode $06 readiness check: tests 0xF68A bit 2 (EVAP System) [unused] */

undefined2 obd_m06_rdy_evap(void)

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
    if ((uVar1 & 4) == 4) {
      uVar1 = v_obd_rdy_lo;
      if ((uVar1 & 4) == 4) {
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
0bdc48  mov [-r0],r6
0bdc4a  calls 0x0afa92
0bdc4e  movb RL6,RL4
0bdc50  cmpb RL6,#0x1
0bdc52  jmpr cc_NE,0x0bdc58
0bdc54  movb RL4,#0x3
0bdc56  jmpr cc_UC,0x0bdc86
0bdc58  LAB_0bdc58: mov r4,0xf688
0bdc5c  mov r5,0xf68a
0bdc60  and r4,#0x0
0bdc62  and r5,#0x4
0bdc64  sub r4,#0x0
0bdc66  subc r5,#0x4
0bdc68  jmpr cc_NE,0x0bdc84
0bdc6a  mov r4,0xf688
0bdc6e  mov r5,0xf68a
0bdc72  and r4,#0x4
0bdc74  and r5,#0x0
0bdc76  sub r4,#0x4
0bdc78  subc r5,#0x0
0bdc7a  jmpr cc_NE,0x0bdc80
0bdc7c  movb RL4,#0x1
0bdc7e  jmpr cc_UC,0x0bdc86
0bdc80  LAB_0bdc80: movb RL4,#0x0
0bdc82  jmpr cc_UC,0x0bdc86
0bdc84  LAB_0bdc84: movb RL4,#0x2
0bdc86  LAB_0bdc86: mov r6,[r0+]
0bdc88  rets
*/
