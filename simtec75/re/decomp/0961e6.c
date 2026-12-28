// inj_force_open @ 0961e6  (108 bytes)

/* Holds one injector open: interrupt and compare off, pin low. R12 = injector index in firing order
   (0 = cylinder 1 on P2.0, 1 = cylinder 3 on P2.2, 2 = cylinder 4 on P2.3, 3 = cylinder 2 on P2.1).
   Only used by the tester's direct output control diag_ae_cyl_outputs 0b92b0 */

void inj_force_open(char param_1)

{
  if (param_1 == '\0') {
    CC0IC = 0;
    __atomic(1);
    CCM0 = CCM0 | 0xf;
    DP2 = DP2 & 0xfffe | 1;
    P2 = P2 & 0xfffe;
    return;
  }
  if (param_1 != '\x01') {
    if (param_1 != '\x02') {
      if (param_1 == '\x03') {
        CC1IC = 0;
        __atomic(1);
        CCM0 = CCM0 | 0xf0;
        DP2 = DP2 & 0xfffd | 2;
        P2 = P2 & 0xfffd;
      }
      return;
    }
    CC3IC = 0;
    __atomic(1);
    CCM0 = CCM0 & 0xfff;
    DP2 = DP2 & 0xfff7 | 8;
    P2 = P2 & 0xfff7;
    return;
  }
  CC2IC = 0;
  __atomic(1);
  CCM0 = CCM0 & 0xf0ff;
  DP2 = DP2 & 0xfffb | 4;
  P2 = P2 & 0xfffb;
  return;
}


/* ---- disassembly ----
0961e6  mov r1,r12
0961e8  cmpb RL1,#0x0
0961ea  jmpr cc_EQ,0x0961fa
0961ec  cmpb RL1,#0x1
0961ee  jmpr cc_EQ,0x096210
0961f0  cmpb RL1,#0x2
0961f2  jmpr cc_EQ,0x096226
0961f4  cmpb RL1,#0x3
0961f6  jmpr cc_EQ,0x09623c
0961f8  jmpr cc_UC,0x096250
0961fa  LAB_0961fa: mov 0xff78,#0x0
0961fe  atomic #0x1
096200  bfldl 0xff52,#0x0,#0xf
096204  extr #0x1
096206  bclr 0xffc2.0x0
096208  bset 0xffc0.0x0
09620a  bset 0xffc2.0x0
09620c  bclr 0xffc0.0x0
09620e  rets
096210  LAB_096210: mov 0xff7c,#0x0
096214  atomic #0x1
096216  bfldh 0xff52,#0xf,#0x0
09621a  extr #0x1
09621c  bclr 0xffc2.0x2
09621e  bset 0xffc0.0x2
096220  bset 0xffc2.0x2
096222  bclr 0xffc0.0x2
096224  rets
096226  LAB_096226: mov 0xff7e,#0x0
09622a  atomic #0x1
09622c  bfldh 0xff52,#0xf0,#0x0
096230  extr #0x1
096232  bclr 0xffc2.0x3
096234  bset 0xffc0.0x3
096236  bset 0xffc2.0x3
096238  bclr 0xffc0.0x3
09623a  rets
09623c  LAB_09623c: mov 0xff7a,#0x0
096240  atomic #0x1
096242  bfldl 0xff52,#0x0,#0xf0
096246  extr #0x1
096248  bclr 0xffc2.0x1
09624a  bset 0xffc0.0x1
09624c  bset 0xffc2.0x1
09624e  bclr 0xffc0.0x1
096250  LAB_096250: rets
*/
