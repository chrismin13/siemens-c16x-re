// io_isr_cc17 @ 0a2270  (72 bytes)

/* Interrupt CC17: makes the pulsed output P8.1 for a variable-speed fan (period F726, on time F728
   from 0b663c, pin low = on). Only switched on when cal 0x70830 bits 0 and 1 are 3 (FD76.9,
   097e2c); on this car they are 2, so it never runs */

void io_isr_cc17(void)

{
  short sVar1;
  ushort uVar2;
  short in_r1;
  
  if ((P8 & 2) == 0) {
    sVar1 = CC17 + DAT_00f728;
    uVar2 = T8 - CC17;
    CC17 = sVar1;
    if (DAT_00f728 <= uVar2) {
      P8 = P8 | 2;
      T3IC = T3IC | 0x80;
    }
  }
  else {
    sVar1 = CC17 + (DAT_00f726 - in_r1);
    uVar2 = T8 - CC17;
    CC17 = sVar1;
    if ((ushort)(DAT_00f726 - in_r1) <= uVar2) {
      P8 = P8 & 0xfffd;
      T3IC = T3IC | 0x80;
    }
  }
  return;
}


/* ---- disassembly ----
0a2270  scxt 0xfe10,#0xf35a
0a2274  jb 0xffd4.0x1,0x0a2296
0a2278  mov r1,0xf728
0a227c  mov r0,0xfe62
0a2280  add 0xfe62,r1
0a2284  neg r0
0a2286  add r0,0xf052
0a228a  cmp r0,r1
0a228c  jmpr cc_C,0x0a22b4
0a228e  bset 0xffd4.0x1
0a2290  extr #0x1
0a2292  bset 0xff62.0x7
0a2294  jmpr cc_UC,0x0a22b4
0a2296  LAB_0a2296: neg r1
0a2298  add r1,0xf726
0a229c  mov r0,0xfe62
0a22a0  add 0xfe62,r1
0a22a4  neg r0
0a22a6  add r0,0xf052
0a22aa  cmp r0,r1
0a22ac  jmpr cc_C,0x0a22b4
0a22ae  bclr 0xffd4.0x1
0a22b0  extr #0x1
0a22b2  bset 0xff62.0x7
0a22b4  LAB_0a22b4: pop 0xfe10
0a22b6  reti
*/
