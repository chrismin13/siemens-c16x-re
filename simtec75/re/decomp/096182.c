// inj_force_closed @ 096182  (100 bytes)

/* Holds one injector closed: interrupt and compare off, pin high. R12 = injector index in firing
   order (0 = cylinder 1 on P2.0, 1 = cylinder 3 on P2.2, 2 = cylinder 4 on P2.3, 3 = cylinder 2 on
   P2.1). Only used by the tester's direct output control diag_ae_cyl_outputs 0b92b0 */

void inj_force_closed(char param_1)

{
  if (param_1 == '\0') {
    CC0IC = 0;
    __atomic(1);
    CCM0 = CCM0 | 0xf;
    P2 = P2 | 1;
    DP2 = DP2 & 0xfffe | 1;
    return;
  }
  if (param_1 != '\x01') {
    if (param_1 != '\x02') {
      if (param_1 == '\x03') {
        CC1IC = 0;
        __atomic(1);
        CCM0 = CCM0 | 0xf0;
        P2 = P2 | 2;
        DP2 = DP2 & 0xfffd | 2;
      }
      return;
    }
    CC3IC = 0;
    __atomic(1);
    CCM0 = CCM0 & 0xfff;
    P2 = P2 | 8;
    DP2 = DP2 & 0xfff7 | 8;
    return;
  }
  CC2IC = 0;
  __atomic(1);
  CCM0 = CCM0 & 0xf0ff;
  P2 = P2 | 4;
  DP2 = DP2 & 0xfffb | 4;
  return;
}


/* ---- disassembly ----
096182  mov r1,r12
096184  cmpb RL1,#0x0
096186  jmpr cc_EQ,0x096196
096188  cmpb RL1,#0x1
09618a  jmpr cc_EQ,0x0961aa
09618c  cmpb RL1,#0x2
09618e  jmpr cc_EQ,0x0961be
096190  cmpb RL1,#0x3
096192  jmpr cc_EQ,0x0961d2
096194  jmpr cc_UC,0x0961e4
096196  LAB_096196: mov 0xff78,#0x0
09619a  atomic #0x1
09619c  bfldl 0xff52,#0x0,#0xf
0961a0  extr #0x1
0961a2  bclr 0xffc2.0x0
0961a4  bset 0xffc0.0x0
0961a6  bset 0xffc2.0x0
0961a8  rets
0961aa  LAB_0961aa: mov 0xff7c,#0x0
0961ae  atomic #0x1
0961b0  bfldh 0xff52,#0xf,#0x0
0961b4  extr #0x1
0961b6  bclr 0xffc2.0x2
0961b8  bset 0xffc0.0x2
0961ba  bset 0xffc2.0x2
0961bc  rets
0961be  LAB_0961be: mov 0xff7e,#0x0
0961c2  atomic #0x1
0961c4  bfldh 0xff52,#0xf0,#0x0
0961c8  extr #0x1
0961ca  bclr 0xffc2.0x3
0961cc  bset 0xffc0.0x3
0961ce  bset 0xffc2.0x3
0961d0  rets
0961d2  LAB_0961d2: mov 0xff7a,#0x0
0961d6  atomic #0x1
0961d8  bfldl 0xff52,#0x0,#0xf0
0961dc  extr #0x1
0961de  bclr 0xffc2.0x1
0961e0  bset 0xffc0.0x1
0961e2  bset 0xffc2.0x1
0961e4  LAB_0961e4: rets
*/
