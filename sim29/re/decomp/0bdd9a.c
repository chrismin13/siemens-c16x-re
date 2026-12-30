// obd_m06_rdy_o2_b1s1_sw @ 0bdd9a  (88 bytes)

/* Mode $06 readiness check (MID $01 TID $03..$06/$90/$91 O2 B1S1 switch): tests 0xF68A bit 5 &
   [0x927CC] */

undefined2 obd_m06_rdy_o2_b1s1_sw(void)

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
0bdd9a  mov [-r0],r6
0bdd9c  calls 0x0afa92
0bdda0  movb RL6,RL4
0bdda2  cmpb RL6,#0x1
0bdda4  jmpr cc_NE,0x0bddaa
0bdda6  movb RL4,#0x3
0bdda8  jmpr cc_UC,0x0bddee
0bddaa  LAB_0bddaa: mov r4,0xf688
0bddae  mov r5,0xf68a
0bddb2  and r4,#0x0
0bddb4  and r5,#0x20
0bddb8  sub r4,#0x0
0bddba  subc r5,#0x20
0bddbe  jmpr cc_NE,0x0bddec
0bddc0  mov r4,0x67cc
0bddc4  mov r5,[r4]
0bddc6  shr r5,#0x6
0bddc8  and r5,#0x1
0bddca  cmp r5,#0x0
0bddcc  bmovn 0xff10.0x6,0xff10.0x3
0bddd0  jnb 0xff10.0x6,0x0bdde4
0bddd4  mov r5,[r4]
0bddd6  shr r5,#0x7
0bddd8  and r5,#0x1
0bddda  cmp r5,#0x0
0bdddc  bmovn 0xff10.0x6,0xff10.0x3
0bdde0  jnb 0xff10.0x6,0x0bdde8
0bdde4  LAB_0bdde4: movb RL4,#0x0
0bdde6  jmpr cc_UC,0x0bddee
0bdde8  LAB_0bdde8: movb RL4,#0x1
0bddea  jmpr cc_UC,0x0bddee
0bddec  LAB_0bddec: movb RL4,#0x2
0bddee  LAB_0bddee: mov r6,[r0+]
0bddf0  rets
*/
