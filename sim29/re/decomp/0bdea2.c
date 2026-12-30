// obd_m06_rdy_o2_b1s2_b @ 0bdea2  (88 bytes)

/* Mode $06 readiness check (MID $02 TID $91 O2 B1S2): tests 0xF68A bit 5 & [0x927AE] */

undefined2 obd_m06_rdy_o2_b1s2_b(void)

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
0bdea2  mov [-r0],r6
0bdea4  calls 0x0afa92
0bdea8  movb RL6,RL4
0bdeaa  cmpb RL6,#0x1
0bdeac  jmpr cc_NE,0x0bdeb2
0bdeae  movb RL4,#0x3
0bdeb0  jmpr cc_UC,0x0bdef6
0bdeb2  LAB_0bdeb2: mov r4,0xf688
0bdeb6  mov r5,0xf68a
0bdeba  and r4,#0x0
0bdebc  and r5,#0x20
0bdec0  sub r4,#0x0
0bdec2  subc r5,#0x20
0bdec6  jmpr cc_NE,0x0bdef4
0bdec8  mov r4,0x67ae
0bdecc  mov r5,[r4]
0bdece  shr r5,#0x6
0bded0  and r5,#0x1
0bded2  cmp r5,#0x0
0bded4  bmovn 0xff10.0x6,0xff10.0x3
0bded8  jnb 0xff10.0x6,0x0bdeec
0bdedc  mov r5,[r4]
0bdede  shr r5,#0x7
0bdee0  and r5,#0x1
0bdee2  cmp r5,#0x0
0bdee4  bmovn 0xff10.0x6,0xff10.0x3
0bdee8  jnb 0xff10.0x6,0x0bdef0
0bdeec  LAB_0bdeec: movb RL4,#0x0
0bdeee  jmpr cc_UC,0x0bdef6
0bdef0  LAB_0bdef0: movb RL4,#0x1
0bdef2  jmpr cc_UC,0x0bdef6
0bdef4  LAB_0bdef4: movb RL4,#0x2
0bdef6  LAB_0bdef6: mov r6,[r0+]
0bdef8  rets
*/
