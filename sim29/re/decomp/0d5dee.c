// thr_tps_grad_10ms @ 0d5dee  (98 bytes)

/* 10 ms (task 0x0E 0d27fa) throttle position 4-sample ring buffer (0xF3FB..0xF401) & 40 ms
   delta/sign calculator (0xE33C, 0xFD78.10); triggers 0ab47e every 4 passes */

void thr_tps_grad_10ms(void)

{
  char cVar1;
  ushort uVar2;
  
  DAT_00f401 = DAT_00f400;
  DAT_00f400 = DAT_00f3ff;
  DAT_00f3ff = DAT_00f3fc;
  DAT_00f3fc = DAT_00f3fb;
  cVar1 = DAT_00e33d;
  if (cVar1 == '\0') {
    tq_low_load_flag_40ms();
    DAT_00e33d = 3;
  }
  else {
    cVar1 = DAT_00e33d;
    DAT_00e33d = cVar1 + -1;
  }
  if (DAT_00f401 <= DAT_00f3fb) {
    DAT_00e33c = DAT_00f3fb - DAT_00f401;
    uVar2 = DAT_00fd78;
    DAT_00fd78 = uVar2 | 0x400;
    return;
  }
  DAT_00e33c = DAT_00f401 - DAT_00f3fb;
  uVar2 = DAT_00fd78;
  DAT_00fd78 = uVar2 & 0xfbff;
  return;
}


/* ---- disassembly ----
0d5dee  movb RL4,0xf400
0d5df2  movb 0xf401,RL4
0d5df6  movb RL5,0xf3ff
0d5dfa  movb 0xf400,RL5
0d5dfe  movb RL3,0xf3fc
0d5e02  movb 0xf3ff,RL3
0d5e06  movb RL2,0xf3fb
0d5e0a  movb 0xf3fc,RL2
0d5e0e  movb RL1,0xe33d
0d5e12  cmpb RL1,#0x0
0d5e14  jmpr cc_NE,0x0d5e22
0d5e16  calls 0x0ab47e
0d5e1a  movb RL4,#0x3
0d5e1c  movb 0xe33d,RL4
0d5e20  jmpr cc_UC,0x0d5e26
0d5e22  LAB_0d5e22: addb 0xe33d,0xff1e
0d5e26  LAB_0d5e26: movb RL4,0xf3fb
0d5e2a  cmpb RL4,0xf401
0d5e2e  jmpr cc_NC,0x0d5e40
0d5e30  movb RL5,0xf401
0d5e34  subb RL5,0xf3fb
0d5e38  movb 0xe33c,RL5
0d5e3c  bclr 0xfd78.0xa
0d5e3e  rets
0d5e40  LAB_0d5e40: movb RL4,0xf3fb
0d5e44  subb RL4,0xf401
0d5e48  movb 0xe33c,RL4
0d5e4c  bset 0xfd78.0xa
0d5e4e  rets
*/
