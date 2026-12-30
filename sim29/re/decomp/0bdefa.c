// obd_m06_rdy_o2h_b1s1 @ 0bdefa  (88 bytes)

/* Mode $06 readiness check (MID $41 TID $90 O2 Heater B1S1): tests 0xF68A bit 6 & [0x92808] */

undefined2 obd_m06_rdy_o2h_b1s1(void)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  undefined2 uVar4;
  
  cVar3 = obd_readiness_compute();
  if (cVar3 == '\x01') {
    uVar4 = 3;
  }
  else {
    uVar1 = v_obd_rdy_hi;
    if ((uVar1 & 0x40) == 0x40) {
      uVar4 = PSW;
      uVar1 = PSW;
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      if ((uVar1 & 0x40) != 0) {
        uVar4 = PSW;
        uVar1 = PSW;
        uVar2 = PSW;
        PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
        uVar1 = PSW;
        if ((uVar1 & 0x40) == 0) {
          return 1;
        }
      }
      uVar4 = 0;
    }
    else {
      uVar4 = 2;
    }
  }
  return uVar4;
}


/* ---- disassembly ----
0bdefa  mov [-r0],r6
0bdefc  calls 0x0afa92
0bdf00  movb RL6,RL4
0bdf02  cmpb RL6,#0x1
0bdf04  jmpr cc_NE,0x0bdf0a
0bdf06  movb RL4,#0x3
0bdf08  jmpr cc_UC,0x0bdf4e
0bdf0a  LAB_0bdf0a: mov r4,0xf688
0bdf0e  mov r5,0xf68a
0bdf12  and r4,#0x0
0bdf14  and r5,#0x40
0bdf18  sub r4,#0x0
0bdf1a  subc r5,#0x40
0bdf1e  jmpr cc_NE,0x0bdf4c
0bdf20  mov r4,0x6808
0bdf24  mov r5,[r4]
0bdf26  shr r5,#0x6
0bdf28  and r5,#0x1
0bdf2a  cmp r5,#0x0
0bdf2c  bmovn 0xff10.0x6,0xff10.0x3
0bdf30  jnb 0xff10.0x6,0x0bdf44
0bdf34  mov r5,[r4]
0bdf36  shr r5,#0x7
0bdf38  and r5,#0x1
0bdf3a  cmp r5,#0x0
0bdf3c  bmovn 0xff10.0x6,0xff10.0x3
0bdf40  jnb 0xff10.0x6,0x0bdf48
0bdf44  LAB_0bdf44: movb RL4,#0x0
0bdf46  jmpr cc_UC,0x0bdf4e
0bdf48  LAB_0bdf48: movb RL4,#0x1
0bdf4a  jmpr cc_UC,0x0bdf4e
0bdf4c  LAB_0bdf4c: movb RL4,#0x2
0bdf4e  LAB_0bdf4e: mov r6,[r0+]
0bdf50  rets
*/
