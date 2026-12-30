// obd_m06_rdy_o2_b1s1_v @ 0bdd1e  (124 bytes)

/* Mode $06 readiness check (MID $01 TID $01/$02 O2 B1S1 voltage): tests 0xF68A bit 5 & fault words
   [0x927CC]/[0x927C2] */

undefined2 obd_m06_rdy_o2_b1s1_v(void)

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
        if ((uVar1 & 0x40) != 0) {
          uVar4 = PSW;
          uVar1 = PSW;
          uVar2 = PSW;
          PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
          uVar1 = PSW;
          if ((uVar1 & 0x40) == 0) {
            uVar4 = PSW;
            uVar1 = PSW;
            uVar2 = PSW;
            PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
            uVar1 = PSW;
            if ((uVar1 & 0x40) == 0) {
              return 1;
            }
          }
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
0bdd1e  mov [-r0],r6
0bdd20  calls 0x0afa92
0bdd24  movb RL6,RL4
0bdd26  cmpb RL6,#0x1
0bdd28  jmpr cc_NE,0x0bdd2e
0bdd2a  movb RL4,#0x3
0bdd2c  jmpr cc_UC,0x0bdd96
0bdd2e  LAB_0bdd2e: mov r4,0xf688
0bdd32  mov r5,0xf68a
0bdd36  and r4,#0x0
0bdd38  and r5,#0x20
0bdd3c  sub r4,#0x0
0bdd3e  subc r5,#0x20
0bdd42  jmpr cc_NE,0x0bdd94
0bdd44  mov r4,0x67cc
0bdd48  mov r5,[r4]
0bdd4a  shr r5,#0x6
0bdd4c  and r5,#0x1
0bdd4e  cmp r5,#0x0
0bdd50  bmovn 0xff10.0x6,0xff10.0x3
0bdd54  jnb 0xff10.0x6,0x0bdd8c
0bdd58  mov r5,0x67c2
0bdd5c  mov r2,[r5]
0bdd5e  shr r2,#0x6
0bdd60  and r2,#0x1
0bdd62  cmp r2,#0x0
0bdd64  bmovn 0xff10.0x6,0xff10.0x3
0bdd68  jnb 0xff10.0x6,0x0bdd8c
0bdd6c  mov r2,[r4]
0bdd6e  shr r2,#0x7
0bdd70  and r2,#0x1
0bdd72  cmp r2,#0x0
0bdd74  bmovn 0xff10.0x6,0xff10.0x3
0bdd78  jb 0xff10.0x6,0x0bdd8c
0bdd7c  mov r2,[r5]
0bdd7e  shr r2,#0x7
0bdd80  and r2,#0x1
0bdd82  cmp r2,#0x0
0bdd84  bmovn 0xff10.0x6,0xff10.0x3
0bdd88  jnb 0xff10.0x6,0x0bdd90
0bdd8c  LAB_0bdd8c: movb RL4,#0x0
0bdd8e  jmpr cc_UC,0x0bdd96
0bdd90  LAB_0bdd90: movb RL4,#0x1
0bdd92  jmpr cc_UC,0x0bdd96
0bdd94  LAB_0bdd94: movb RL4,#0x2
0bdd96  LAB_0bdd96: mov r6,[r0+]
0bdd98  rets
*/
