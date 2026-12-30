// obd_m06_rdy_o2_b1s2_a @ 0bde4a  (88 bytes)

/* Mode $06 readiness check (MID $02 TID $90 O2 B1S2): tests 0xF68A bit 5 & [0x927B8] */

undefined2 obd_m06_rdy_o2_b1s2_a(void)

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
0bde4a  mov [-r0],r6
0bde4c  calls 0x0afa92
0bde50  movb RL6,RL4
0bde52  cmpb RL6,#0x1
0bde54  jmpr cc_NE,0x0bde5a
0bde56  movb RL4,#0x3
0bde58  jmpr cc_UC,0x0bde9e
0bde5a  LAB_0bde5a: mov r4,0xf688
0bde5e  mov r5,0xf68a
0bde62  and r4,#0x0
0bde64  and r5,#0x20
0bde68  sub r4,#0x0
0bde6a  subc r5,#0x20
0bde6e  jmpr cc_NE,0x0bde9c
0bde70  mov r4,0x67b8
0bde74  mov r5,[r4]
0bde76  shr r5,#0x6
0bde78  and r5,#0x1
0bde7a  cmp r5,#0x0
0bde7c  bmovn 0xff10.0x6,0xff10.0x3
0bde80  jnb 0xff10.0x6,0x0bde94
0bde84  mov r5,[r4]
0bde86  shr r5,#0x7
0bde88  and r5,#0x1
0bde8a  cmp r5,#0x0
0bde8c  bmovn 0xff10.0x6,0xff10.0x3
0bde90  jnb 0xff10.0x6,0x0bde98
0bde94  LAB_0bde94: movb RL4,#0x0
0bde96  jmpr cc_UC,0x0bde9e
0bde98  LAB_0bde98: movb RL4,#0x1
0bde9a  jmpr cc_UC,0x0bde9e
0bde9c  LAB_0bde9c: movb RL4,#0x2
0bde9e  LAB_0bde9e: mov r6,[r0+]
0bdea0  rets
*/
