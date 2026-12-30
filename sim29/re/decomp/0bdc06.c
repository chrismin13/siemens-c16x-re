// obd_m06_rdy_hcat @ 0bdc06  (66 bytes)

/* Mode $06 readiness check: tests 0xF68A bit 1 (Heated Catalyst) [unused] */

undefined2 obd_m06_rdy_hcat(void)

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
    if ((uVar1 & 2) == 2) {
      uVar1 = v_obd_rdy_lo;
      if ((uVar1 & 2) == 2) {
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
0bdc06  mov [-r0],r6
0bdc08  calls 0x0afa92
0bdc0c  movb RL6,RL4
0bdc0e  cmpb RL6,#0x1
0bdc10  jmpr cc_NE,0x0bdc16
0bdc12  movb RL4,#0x3
0bdc14  jmpr cc_UC,0x0bdc44
0bdc16  LAB_0bdc16: mov r4,0xf688
0bdc1a  mov r5,0xf68a
0bdc1e  and r4,#0x0
0bdc20  and r5,#0x2
0bdc22  sub r4,#0x0
0bdc24  subc r5,#0x2
0bdc26  jmpr cc_NE,0x0bdc42
0bdc28  mov r4,0xf688
0bdc2c  mov r5,0xf68a
0bdc30  and r4,#0x2
0bdc32  and r5,#0x0
0bdc34  sub r4,#0x2
0bdc36  subc r5,#0x0
0bdc38  jmpr cc_NE,0x0bdc3e
0bdc3a  movb RL4,#0x1
0bdc3c  jmpr cc_UC,0x0bdc44
0bdc3e  LAB_0bdc3e: movb RL4,#0x0
0bdc40  jmpr cc_UC,0x0bdc44
0bdc42  LAB_0bdc42: movb RL4,#0x2
0bdc44  LAB_0bdc44: mov r6,[r0+]
0bdc46  rets
*/
