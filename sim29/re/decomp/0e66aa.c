// inj_test_pulse @ 0e66aa  (296 bytes)

/* Single injector actuator test pulse: R12=0..3 (CC5/P2.5, CC6/P2.6, CC1/P2.1, CC4/P2.4), R13=open
   duration in T1 ticks (2.667 us); requires state 0xF557[i]==0x0E (S75 09603e) */

void inj_test_pulse(byte param_1,ushort param_2)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  
  if ((&v_inj_cyl_state)[param_1] == '\x0e') {
    if (param_1 == 0) {
      CC5IC = 0;
      uVar3 = CCM1;
      CCM1 = uVar3 | 0xf0;
      uVar3 = DP2;
      DP2 = uVar3 & 0xffdf;
      uVar3 = P2;
      P2 = uVar3 | 0x20;
      uVar3 = DP2;
      DP2 = uVar3 | 0x20;
      CC5IC = 0x5c;
      uVar3 = P2;
      P2 = uVar3 & 0xffdf;
      sVar1 = T1;
      CC5 = sVar1 + param_2;
      uVar3 = CCM1;
      CCM1 = uVar3 & 0xff2f | 0xf0;
      if (param_2 < 0x8000) {
        sVar1 = T1;
        sVar2 = CC5;
        if ((ushort)(sVar1 - sVar2) < 0x8000) {
          uVar3 = CCM1;
          CCM1 = uVar3 | 0xf0;
          uVar3 = P2;
          P2 = uVar3 | 0x20;
        }
      }
    }
    else if (param_1 == 1) {
      CC6IC = 0;
      uVar3 = CCM1;
      CCM1 = uVar3 & 0xf0ff;
      uVar3 = DP2;
      DP2 = uVar3 & 0xffbf;
      uVar3 = P2;
      P2 = uVar3 | 0x40;
      uVar3 = DP2;
      DP2 = uVar3 | 0x40;
      CC6IC = 0x5d;
      uVar3 = P2;
      P2 = uVar3 & 0xffbf;
      sVar1 = T1;
      CC6 = sVar1 + param_2;
      uVar3 = CCM1;
      CCM1 = uVar3 & 0xf0ff | 0xd00;
      if (param_2 < 0x8000) {
        sVar1 = T1;
        sVar2 = CC6;
        if ((ushort)(sVar1 - sVar2) < 0x8000) {
          uVar3 = CCM1;
          CCM1 = uVar3 & 0xf0ff;
          uVar3 = P2;
          P2 = uVar3 | 0x40;
          return;
        }
      }
    }
    else if (param_1 == 2) {
      CC1IC = 0;
      uVar3 = CCM0;
      CCM0 = uVar3 | 0xf0;
      uVar3 = DP2;
      DP2 = uVar3 & 0xfffd;
      uVar3 = P2;
      P2 = uVar3 | 2;
      uVar3 = DP2;
      DP2 = uVar3 | 2;
      CC1IC = 0x5e;
      uVar3 = P2;
      P2 = uVar3 & 0xfffd;
      sVar1 = T1;
      CC1 = sVar1 + param_2;
      uVar3 = CCM0;
      CCM0 = uVar3 & 0xff2f | 0xf0;
      if (param_2 < 0x8000) {
        sVar1 = T1;
        sVar2 = CC1;
        if ((ushort)(sVar1 - sVar2) < 0x8000) {
          uVar3 = CCM0;
          CCM0 = uVar3 | 0xf0;
          uVar3 = P2;
          P2 = uVar3 | 2;
          return;
        }
      }
    }
    else if (param_1 == 3) {
      CC4IC = 0;
      uVar3 = CCM1;
      CCM1 = uVar3 | 0xf;
      uVar3 = DP2;
      DP2 = uVar3 & 0xffef;
      uVar3 = P2;
      P2 = uVar3 | 0x10;
      uVar3 = DP2;
      DP2 = uVar3 | 0x10;
      CC4IC = 0x5f;
      uVar3 = P2;
      P2 = uVar3 & 0xffef;
      sVar1 = T1;
      CC4 = sVar1 + param_2;
      uVar3 = CCM1;
      CCM1 = uVar3 & 0xfff2 | 0xf;
      if (param_2 < 0x8000) {
        sVar1 = T1;
        sVar2 = CC4;
        if ((ushort)(sVar1 - sVar2) < 0x8000) {
          uVar3 = CCM1;
          CCM1 = uVar3 | 0xf;
          uVar3 = P2;
          P2 = uVar3 | 0x10;
          return;
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
0e66aa  mov r4,r12
0e66ac  movbz r4,RL4
0e66ae  movb RL5,[r4+#0xf557]
0e66b2  cmpb RL5,#0xe
0e66b6  jmpa cc_NE,0x0e67d0
0e66ba  mov r4,r12
0e66bc  cmpb RL4,#0x0
0e66be  jmpr cc_EQ,0x0e66d0
0e66c0  cmpb RL4,#0x1
0e66c2  jmpr cc_EQ,0x0e670a
0e66c4  cmpb RL4,#0x2
0e66c6  jmpr cc_EQ,0x0e674a
0e66c8  cmpb RL4,#0x3
0e66ca  jmpr cc_EQ,0x0e678a
0e66cc  jmpa cc_UC,0x0e67d0
0e66d0  LAB_0e66d0: mov 0xff82,#0x0
0e66d4  bfldl 0xff54,#0x0,#0xf0
0e66d8  extr #0x1
0e66da  bclr 0xffc2.0x5
0e66dc  bset 0xffc0.0x5
0e66de  bset 0xffc2.0x5
0e66e0  mov 0xff82,#0x5c
0e66e4  bclr 0xffc0.0x5
0e66e6  mov r4,0xfe52
0e66ea  add r4,r13
0e66ec  mov 0xfe8a,r4
0e66f0  bfldl 0xff54,#0xd0,#0xf0
0e66f4  cmp r13,#0x8000
0e66f8  jmpr cc_NC,0x0e67d0
0e66fa  mov r4,0xfe52
0e66fe  sub r4,0xfe8a
0e6702  cmp r4,#0x7fff
0e6706  jmpr cc_UGT,0x0e67d0
0e6708  jmpr cc_UC,0x0e67ca
0e670a  LAB_0e670a: mov 0xff84,#0x0
0e670e  bfldh 0xff54,#0xf,#0x0
0e6712  extr #0x1
0e6714  bclr 0xffc2.0x6
0e6716  bset 0xffc0.0x6
0e6718  bset 0xffc2.0x6
0e671a  mov 0xff84,#0x5d
0e671e  bclr 0xffc0.0x6
0e6720  mov r4,0xfe52
0e6724  add r4,r13
0e6726  mov 0xfe8c,r4
0e672a  bfldh 0xff54,#0xf,#0xd
0e672e  cmp r13,#0x8000
0e6732  jmpr cc_NC,0x0e67d0
0e6734  mov r4,0xfe52
0e6738  sub r4,0xfe8c
0e673c  cmp r4,#0x7fff
0e6740  jmpr cc_UGT,0x0e67d0
0e6742  bfldh 0xff54,#0xf,#0x0
0e6746  bset 0xffc0.0x6
0e6748  rets
0e674a  LAB_0e674a: mov 0xff7a,#0x0
0e674e  bfldl 0xff52,#0x0,#0xf0
0e6752  extr #0x1
0e6754  bclr 0xffc2.0x1
0e6756  bset 0xffc0.0x1
0e6758  bset 0xffc2.0x1
0e675a  mov 0xff7a,#0x5e
0e675e  bclr 0xffc0.0x1
0e6760  mov r4,0xfe52
0e6764  add r4,r13
0e6766  mov 0xfe82,r4
0e676a  bfldl 0xff52,#0xd0,#0xf0
0e676e  cmp r13,#0x8000
0e6772  jmpr cc_NC,0x0e67d0
0e6774  mov r4,0xfe52
0e6778  sub r4,0xfe82
0e677c  cmp r4,#0x7fff
0e6780  jmpr cc_UGT,0x0e67d0
0e6782  bfldl 0xff52,#0x0,#0xf0
0e6786  bset 0xffc0.0x1
0e6788  rets
0e678a  LAB_0e678a: mov 0xff80,#0x0
0e678e  bfldl 0xff54,#0x0,#0xf
0e6792  extr #0x1
0e6794  bclr 0xffc2.0x4
0e6796  bset 0xffc0.0x4
0e6798  bset 0xffc2.0x4
0e679a  mov 0xff80,#0x5f
0e679e  bclr 0xffc0.0x4
0e67a0  mov r4,0xfe52
0e67a4  add r4,r13
0e67a6  mov 0xfe88,r4
0e67aa  bfldl 0xff54,#0xd,#0xf
0e67ae  cmp r13,#0x8000
0e67b2  jmpr cc_NC,0x0e67d0
0e67b4  mov r4,0xfe52
0e67b8  sub r4,0xfe88
0e67bc  cmp r4,#0x7fff
0e67c0  jmpr cc_UGT,0x0e67d0
0e67c2  bfldl 0xff54,#0x0,#0xf
0e67c6  bset 0xffc0.0x4
0e67c8  rets
0e67ca  LAB_0e67ca: bfldl 0xff54,#0x0,#0xf0
0e67ce  bset 0xffc0.0x5
0e67d0  LAB_0e67d0: rets
*/
