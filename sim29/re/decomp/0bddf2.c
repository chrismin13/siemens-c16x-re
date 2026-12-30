// obd_m06_rdy_o2_b1s1_res @ 0bddf2  (88 bytes)

/* Mode $06 readiness check (MID $01 TID $92/$93 O2 B1S1 response): tests 0xF68A bit 5 & [0x927C2]
    */

undefined2 obd_m06_rdy_o2_b1s1_res(void)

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
    if ((uVar1 & 0x20) == 0x20) {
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
0bddf2  mov [-r0],r6
0bddf4  calls 0x0afa92
0bddf8  movb RL6,RL4
0bddfa  cmpb RL6,#0x1
0bddfc  jmpr cc_NE,0x0bde02
0bddfe  movb RL4,#0x3
0bde00  jmpr cc_UC,0x0bde46
0bde02  LAB_0bde02: mov r4,0xf688
0bde06  mov r5,0xf68a
0bde0a  and r4,#0x0
0bde0c  and r5,#0x20
0bde10  sub r4,#0x0
0bde12  subc r5,#0x20
0bde16  jmpr cc_NE,0x0bde44
0bde18  mov r4,0x67c2
0bde1c  mov r5,[r4]
0bde1e  shr r5,#0x6
0bde20  and r5,#0x1
0bde22  cmp r5,#0x0
0bde24  bmovn 0xff10.0x6,0xff10.0x3
0bde28  jnb 0xff10.0x6,0x0bde3c
0bde2c  mov r5,[r4]
0bde2e  shr r5,#0x7
0bde30  and r5,#0x1
0bde32  cmp r5,#0x0
0bde34  bmovn 0xff10.0x6,0xff10.0x3
0bde38  jnb 0xff10.0x6,0x0bde40
0bde3c  LAB_0bde3c: movb RL4,#0x0
0bde3e  jmpr cc_UC,0x0bde46
0bde40  LAB_0bde40: movb RL4,#0x1
0bde42  jmpr cc_UC,0x0bde46
0bde44  LAB_0bde44: movb RL4,#0x2
0bde46  LAB_0bde46: mov r6,[r0+]
0bde48  rets
*/
