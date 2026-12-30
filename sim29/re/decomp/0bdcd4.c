// obd_m06_rdy_ac @ 0bdcd4  (74 bytes)

/* Mode $06 readiness check: tests 0xF68A bit 4 (A/C Refrigerant) [unused] */

undefined2 obd_m06_rdy_ac(void)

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
    if ((uVar1 & 0x10) == 0x10) {
      uVar1 = v_obd_rdy_lo;
      if ((uVar1 & 0x10) == 0x10) {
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
0bdcd4  mov [-r0],r6
0bdcd6  calls 0x0afa92
0bdcda  movb RL6,RL4
0bdcdc  cmpb RL6,#0x1
0bdcde  jmpr cc_NE,0x0bdce4
0bdce0  movb RL4,#0x3
0bdce2  jmpr cc_UC,0x0bdd1a
0bdce4  LAB_0bdce4: mov r4,0xf688
0bdce8  mov r5,0xf68a
0bdcec  and r4,#0x0
0bdcee  and r5,#0x10
0bdcf2  sub r4,#0x0
0bdcf4  subc r5,#0x10
0bdcf8  jmpr cc_NE,0x0bdd18
0bdcfa  mov r4,0xf688
0bdcfe  mov r5,0xf68a
0bdd02  and r4,#0x10
0bdd06  and r5,#0x0
0bdd08  sub r4,#0x10
0bdd0c  subc r5,#0x0
0bdd0e  jmpr cc_NE,0x0bdd14
0bdd10  movb RL4,#0x1
0bdd12  jmpr cc_UC,0x0bdd1a
0bdd14  LAB_0bdd14: movb RL4,#0x0
0bdd16  jmpr cc_UC,0x0bdd1a
0bdd18  LAB_0bdd18: movb RL4,#0x2
0bdd1a  LAB_0bdd1a: mov r6,[r0+]
0bdd1c  rets
*/
