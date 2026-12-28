// ign_force_off @ 095e76  (100 bytes)

/* Would switch one coil off (R12 = coil index 0 to 3 = pins P2.4, P2.6, P2.7, P2.5: interrupt and
   compare off, pin low). Dead code: no call to it, and its address 0x5E76 appears nowhere in the
   program, so no table or pointer can reach it either */

void ign_force_off(char param_1)

{
  if (param_1 == '\0') {
    CC4IC = 0;
    __atomic(1);
    CCM1 = CCM1 | 0xf;
    P2 = P2 & 0xffef;
    DP2 = DP2 & 0xffef | 0x10;
    return;
  }
  if (param_1 != '\x01') {
    if (param_1 != '\x02') {
      if (param_1 == '\x03') {
        CC5IC = 0;
        __atomic(1);
        CCM1 = CCM1 | 0xf0;
        P2 = P2 & 0xffdf;
        DP2 = DP2 & 0xffdf | 0x20;
      }
      return;
    }
    CC7IC = 0;
    __atomic(1);
    CCM1 = CCM1 & 0xfff;
    P2 = P2 & 0xff7f;
    DP2 = DP2 & 0xff7f | 0x80;
    return;
  }
  CC6IC = 0;
  __atomic(1);
  CCM1 = CCM1 & 0xf0ff;
  P2 = P2 & 0xffbf;
  DP2 = DP2 & 0xffbf | 0x40;
  return;
}


/* ---- disassembly ----
095e76  mov r1,r12
095e78  cmpb RL1,#0x0
095e7a  jmpr cc_EQ,0x095e8a
095e7c  cmpb RL1,#0x1
095e7e  jmpr cc_EQ,0x095e9e
095e80  cmpb RL1,#0x2
095e82  jmpr cc_EQ,0x095eb2
095e84  cmpb RL1,#0x3
095e86  jmpr cc_EQ,0x095ec6
095e88  jmpr cc_UC,0x095ed8
095e8a  LAB_095e8a: mov 0xff80,#0x0
095e8e  atomic #0x1
095e90  bfldl 0xff54,#0x0,#0xf
095e94  extr #0x1
095e96  bclr 0xffc2.0x4
095e98  bclr 0xffc0.0x4
095e9a  bset 0xffc2.0x4
095e9c  rets
095e9e  LAB_095e9e: mov 0xff84,#0x0
095ea2  atomic #0x1
095ea4  bfldh 0xff54,#0xf,#0x0
095ea8  extr #0x1
095eaa  bclr 0xffc2.0x6
095eac  bclr 0xffc0.0x6
095eae  bset 0xffc2.0x6
095eb0  rets
095eb2  LAB_095eb2: mov 0xff86,#0x0
095eb6  atomic #0x1
095eb8  bfldh 0xff54,#0xf0,#0x0
095ebc  extr #0x1
095ebe  bclr 0xffc2.0x7
095ec0  bclr 0xffc0.0x7
095ec2  bset 0xffc2.0x7
095ec4  rets
095ec6  LAB_095ec6: mov 0xff82,#0x0
095eca  atomic #0x1
095ecc  bfldl 0xff54,#0x0,#0xf0
095ed0  extr #0x1
095ed2  bclr 0xffc2.0x5
095ed4  bclr 0xffc0.0x5
095ed6  bset 0xffc2.0x5
095ed8  LAB_095ed8: rets
*/
