// obd_m06_rdy_o2h_b1s2 @ 0bdf52  (88 bytes)

/* Mode $06 readiness check (MID $42 TID $90 O2 Heater B1S2): tests 0xF68A bit 6 & [0x927FE] */

undefined2 obd_m06_rdy_o2h_b1s2(void)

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
0bdf52  mov [-r0],r6
0bdf54  calls 0x0afa92
0bdf58  movb RL6,RL4
0bdf5a  cmpb RL6,#0x1
0bdf5c  jmpr cc_NE,0x0bdf62
0bdf5e  movb RL4,#0x3
0bdf60  jmpr cc_UC,0x0bdfa6
0bdf62  LAB_0bdf62: mov r4,0xf688
0bdf66  mov r5,0xf68a
0bdf6a  and r4,#0x0
0bdf6c  and r5,#0x40
0bdf70  sub r4,#0x0
0bdf72  subc r5,#0x40
0bdf76  jmpr cc_NE,0x0bdfa4
0bdf78  mov r4,0x67fe
0bdf7c  mov r5,[r4]
0bdf7e  shr r5,#0x6
0bdf80  and r5,#0x1
0bdf82  cmp r5,#0x0
0bdf84  bmovn 0xff10.0x6,0xff10.0x3
0bdf88  jnb 0xff10.0x6,0x0bdf9c
0bdf8c  mov r5,[r4]
0bdf8e  shr r5,#0x7
0bdf90  and r5,#0x1
0bdf92  cmp r5,#0x0
0bdf94  bmovn 0xff10.0x6,0xff10.0x3
0bdf98  jnb 0xff10.0x6,0x0bdfa0
0bdf9c  LAB_0bdf9c: movb RL4,#0x0
0bdf9e  jmpr cc_UC,0x0bdfa6
0bdfa0  LAB_0bdfa0: movb RL4,#0x1
0bdfa2  jmpr cc_UC,0x0bdfa6
0bdfa4  LAB_0bdfa4: movb RL4,#0x2
0bdfa6  LAB_0bdfa6: mov r6,[r0+]
0bdfa8  rets
*/
