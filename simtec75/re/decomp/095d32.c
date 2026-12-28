// ign_test_pulse @ 095d32  (324 bytes)

/* One test spark on one coil, engine standing: R12 = coil index in firing order (0 = cylinder 1 on
   P2.4, 1 = cylinder 3 on P2.6, 2 = cylinder 4 on P2.7, 3 = cylinder 2 on P2.5), R13 = charging
   time in ticks of 5.333 us. The pin goes high at once and the timer pulls it low again after R13,
   which makes the spark. Only caller is the tester's spark test 0db33a: 0x13E ticks = 1.7 ms, once
   a second, and only while the normal outputs are blocked for the test (0xF3BE = 5) */

void ign_test_pulse(char param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  if (param_1 == '\0') {
    __atomic(1);
    uVar1 = P2 & 0xffef;
    DP2 = DP2 & 0xffef | 0x10;
    CC4IC = 100;
    P2 = uVar1 | 0x10;
    CC4 = param_2 + T1;
    __atomic(1);
    uVar2 = (CCM1 | 0xf) & 0xfff2;
    CCM1 = uVar2 | 0xf;
    if ((param_2 < 0x8000) && ((ushort)(T1 - CC4) < 0x8000)) {
      __atomic(1);
      CCM1 = uVar2 | 0xf;
      P2 = uVar1;
    }
  }
  else if (param_1 == '\x01') {
    __atomic(1);
    uVar2 = CCM1 & 0xf0ff;
    uVar1 = P2 & 0xffbf;
    DP2 = DP2 & 0xffbf | 0x40;
    CC6IC = 0x65;
    P2 = uVar1 | 0x40;
    CC6 = param_2 + T1;
    __atomic(1);
    CCM1 = uVar2 | 0xd00;
    if ((param_2 < 0x8000) && ((ushort)(T1 - CC6) < 0x8000)) {
      __atomic(1);
      CCM1 = uVar2;
      P2 = uVar1;
    }
  }
  else if (param_1 == '\x02') {
    __atomic(1);
    uVar2 = CCM1 & 0xfff;
    uVar1 = P2 & 0xff7f;
    DP2 = DP2 & 0xff7f | 0x80;
    CC7IC = 0x66;
    P2 = uVar1 | 0x80;
    CC7 = param_2 + T1;
    __atomic(1);
    CCM1 = uVar2 | 0xd000;
    if ((param_2 < 0x8000) && ((ushort)(T1 - CC7) < 0x8000)) {
      __atomic(1);
      CCM1 = uVar2;
      P2 = uVar1;
    }
  }
  else if (param_1 == '\x03') {
    __atomic(1);
    uVar1 = P2 & 0xffdf;
    DP2 = DP2 & 0xffdf | 0x20;
    CC5IC = 0x67;
    P2 = uVar1 | 0x20;
    CC5 = param_2 + T1;
    __atomic(1);
    uVar2 = (CCM1 | 0xf0) & 0xff2f;
    CCM1 = uVar2 | 0xf0;
    if ((param_2 < 0x8000) && ((ushort)(T1 - CC5) < 0x8000)) {
      __atomic(1);
      CCM1 = uVar2 | 0xf0;
      P2 = uVar1;
    }
  }
  return;
}


/* ---- disassembly ----
095d32  mov [-r0],r8
095d34  mov r8,r13
095d36  mov r1,r12
095d38  cmpb RL1,#0x0
095d3a  jmpr cc_EQ,0x095d50
095d3c  cmpb RL1,#0x1
095d3e  jmpr cc_EQ,0x095d9c
095d40  cmpb RL1,#0x2
095d42  jmpa cc_EQ,0x095de8
095d46  cmpb RL1,#0x3
095d48  jmpa cc_EQ,0x095e2e
095d4c  jmpa cc_UC,0x095e72
095d50  LAB_095d50: mov 0xff80,#0x0
095d54  atomic #0x1
095d56  bfldl 0xff54,#0x0,#0xf
095d5a  extr #0x1
095d5c  bclr 0xffc2.0x4
095d5e  bclr 0xffc0.0x4
095d60  bset 0xffc2.0x4
095d62  mov 0xff80,#0x64
095d66  bset 0xffc0.0x4
095d68  mov r12,r8
095d6a  add r12,0xfe52
095d6e  mov 0xfe88,r12
095d72  atomic #0x1
095d74  bfldl 0xff54,#0xd,#0xf
095d78  cmp r8,#0x8000
095d7c  jmpa cc_NC,0x095e72
095d80  mov r12,0xfe52
095d84  sub r12,0xfe88
095d88  cmp r12,#0x7fff
095d8c  jmpa cc_UGT,0x095e72
095d90  atomic #0x1
095d92  bfldl 0xff54,#0x0,#0xf
095d96  bclr 0xffc0.0x4
095d98  jmpa cc_UC,0x095e72
095d9c  LAB_095d9c: mov 0xff84,#0x0
095da0  atomic #0x1
095da2  bfldh 0xff54,#0xf,#0x0
095da6  extr #0x1
095da8  bclr 0xffc2.0x6
095daa  bclr 0xffc0.0x6
095dac  bset 0xffc2.0x6
095dae  mov 0xff84,#0x65
095db2  bset 0xffc0.0x6
095db4  mov r12,r8
095db6  add r12,0xfe52
095dba  mov 0xfe8c,r12
095dbe  atomic #0x1
095dc0  bfldh 0xff54,#0xf,#0xd
095dc4  cmp r8,#0x8000
095dc8  jmpa cc_NC,0x095e72
095dcc  mov r12,0xfe52
095dd0  sub r12,0xfe8c
095dd4  cmp r12,#0x7fff
095dd8  jmpa cc_UGT,0x095e72
095ddc  atomic #0x1
095dde  bfldh 0xff54,#0xf,#0x0
095de2  bclr 0xffc0.0x6
095de4  jmpa cc_UC,0x095e72
095de8  LAB_095de8: mov 0xff86,#0x0
095dec  atomic #0x1
095dee  bfldh 0xff54,#0xf0,#0x0
095df2  extr #0x1
095df4  bclr 0xffc2.0x7
095df6  bclr 0xffc0.0x7
095df8  bset 0xffc2.0x7
095dfa  mov 0xff86,#0x66
095dfe  bset 0xffc0.0x7
095e00  mov r12,r8
095e02  add r12,0xfe52
095e06  mov 0xfe8e,r12
095e0a  atomic #0x1
095e0c  bfldh 0xff54,#0xf0,#0xd0
095e10  cmp r8,#0x8000
095e14  jmpr cc_NC,0x095e72
095e16  mov r12,0xfe52
095e1a  sub r12,0xfe8e
095e1e  cmp r12,#0x7fff
095e22  jmpr cc_UGT,0x095e72
095e24  atomic #0x1
095e26  bfldh 0xff54,#0xf0,#0x0
095e2a  bclr 0xffc0.0x7
095e2c  jmpr cc_UC,0x095e72
095e2e  LAB_095e2e: mov 0xff82,#0x0
095e32  atomic #0x1
095e34  bfldl 0xff54,#0x0,#0xf0
095e38  extr #0x1
095e3a  bclr 0xffc2.0x5
095e3c  bclr 0xffc0.0x5
095e3e  bset 0xffc2.0x5
095e40  mov 0xff82,#0x67
095e44  bset 0xffc0.0x5
095e46  mov r12,r8
095e48  add r12,0xfe52
095e4c  mov 0xfe8a,r12
095e50  atomic #0x1
095e52  bfldl 0xff54,#0xd0,#0xf0
095e56  cmp r8,#0x8000
095e5a  jmpr cc_NC,0x095e72
095e5c  mov r12,0xfe52
095e60  sub r12,0xfe8a
095e64  cmp r12,#0x7fff
095e68  jmpr cc_UGT,0x095e72
095e6a  atomic #0x1
095e6c  bfldl 0xff54,#0x0,#0xf0
095e70  bclr 0xffc0.0x5
095e72  LAB_095e72: mov r8,[r0+]
095e74  rets
*/
