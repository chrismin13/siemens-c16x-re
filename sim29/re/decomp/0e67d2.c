// inj_force_closed @ 0e67d2  (106 bytes)

/* Force injector R12 (0..3 -> CC5/CC6/CC1/CC4) closed: disables CCxIC, CCM mode 0, drives P2.x high
   if state==0x0E (S75 096182) */

void inj_force_closed(byte param_1)

{
  ushort uVar1;
  
  if ((&v_inj_cyl_state)[param_1] == '\x0e') {
    if (param_1 == 0) {
      CC5IC = 0;
      uVar1 = CCM1;
      CCM1 = uVar1 | 0xf0;
      uVar1 = DP2;
      DP2 = uVar1 & 0xffdf;
      uVar1 = P2;
      P2 = uVar1 | 0x20;
      uVar1 = DP2;
      DP2 = uVar1 | 0x20;
    }
    else {
      if (param_1 == 1) {
        CC6IC = 0;
        uVar1 = CCM1;
        CCM1 = uVar1 & 0xf0ff;
        uVar1 = DP2;
        DP2 = uVar1 & 0xffbf;
        uVar1 = P2;
        P2 = uVar1 | 0x40;
        uVar1 = DP2;
        DP2 = uVar1 | 0x40;
        return;
      }
      if (param_1 == 2) {
        CC1IC = 0;
        uVar1 = CCM0;
        CCM0 = uVar1 | 0xf0;
        uVar1 = DP2;
        DP2 = uVar1 & 0xfffd;
        uVar1 = P2;
        P2 = uVar1 | 2;
        uVar1 = DP2;
        DP2 = uVar1 | 2;
        return;
      }
      if (param_1 == 3) {
        CC4IC = 0;
        uVar1 = CCM1;
        CCM1 = uVar1 | 0xf;
        uVar1 = DP2;
        DP2 = uVar1 & 0xffef;
        uVar1 = P2;
        P2 = uVar1 | 0x10;
        uVar1 = DP2;
        DP2 = uVar1 | 0x10;
        return;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0e67d2  mov r4,r12
0e67d4  movbz r4,RL4
0e67d6  movb RL5,[r4+#0xf557]
0e67da  cmpb RL5,#0xe
0e67de  jmpr cc_NE,0x0e683a
0e67e0  mov r4,r12
0e67e2  cmpb RL4,#0x0
0e67e4  jmpr cc_EQ,0x0e682a
0e67e6  cmpb RL4,#0x1
0e67e8  jmpr cc_EQ,0x0e67f4
0e67ea  cmpb RL4,#0x2
0e67ec  jmpr cc_EQ,0x0e6806
0e67ee  cmpb RL4,#0x3
0e67f0  jmpr cc_EQ,0x0e6818
0e67f2  jmpr cc_UC,0x0e683a
0e67f4  LAB_0e67f4: mov 0xff84,#0x0
0e67f8  bfldh 0xff54,#0xf,#0x0
0e67fc  extr #0x1
0e67fe  bclr 0xffc2.0x6
0e6800  bset 0xffc0.0x6
0e6802  bset 0xffc2.0x6
0e6804  rets
0e6806  LAB_0e6806: mov 0xff7a,#0x0
0e680a  bfldl 0xff52,#0x0,#0xf0
0e680e  extr #0x1
0e6810  bclr 0xffc2.0x1
0e6812  bset 0xffc0.0x1
0e6814  bset 0xffc2.0x1
0e6816  rets
0e6818  LAB_0e6818: mov 0xff80,#0x0
0e681c  bfldl 0xff54,#0x0,#0xf
0e6820  extr #0x1
0e6822  bclr 0xffc2.0x4
0e6824  bset 0xffc0.0x4
0e6826  bset 0xffc2.0x4
0e6828  rets
0e682a  LAB_0e682a: mov 0xff82,#0x0
0e682e  bfldl 0xff54,#0x0,#0xf0
0e6832  extr #0x1
0e6834  bclr 0xffc2.0x5
0e6836  bset 0xffc0.0x5
0e6838  bset 0xffc2.0x5
0e683a  LAB_0e683a: rets
*/
