// inj_test_pulse @ 09603e  (324 bytes)

/* One test injection on one injector: R12 = injector index in firing order (0 = cylinder 1 on P2.0,
   1 = cylinder 3 on P2.2, 2 = cylinder 4 on P2.3, 3 = cylinder 2 on P2.1), R13 = open time in ticks
   of 5.333 us. The pin goes low (open) at once and the timer sets it high again. Only caller is the
   tester's injector click test 0db4aa: 0xEA6 ticks = 20 ms, repeated by soft timer 31 (reload 2),
   only while the normal outputs are blocked for the test (0xF3BE = 5) */

void inj_test_pulse(char param_1,ushort param_2)

{
  ushort uVar1;
  
  if (param_1 == '\0') {
    __atomic(1);
    DP2 = DP2 & 0xfffe | 1;
    CC0IC = 0x5c;
    P2 = P2 & 0xfffe;
    CC0 = param_2 + T1;
    __atomic(1);
    uVar1 = (CCM0 | 0xf) & 0xfff2;
    CCM0 = uVar1 | 0xf;
    if ((param_2 < 0x8000) && ((ushort)(T1 - CC0) < 0x8000)) {
      __atomic(1);
      P2 = P2 | 1;
      CCM0 = uVar1 | 0xf;
    }
  }
  else if (param_1 == '\x01') {
    __atomic(1);
    uVar1 = CCM0 & 0xf0ff;
    DP2 = DP2 & 0xfffb | 4;
    CC2IC = 0x5d;
    P2 = P2 & 0xfffb;
    CC2 = param_2 + T1;
    __atomic(1);
    CCM0 = uVar1 | 0xd00;
    if ((param_2 < 0x8000) && ((ushort)(T1 - CC2) < 0x8000)) {
      __atomic(1);
      P2 = P2 | 4;
      CCM0 = uVar1;
    }
  }
  else if (param_1 == '\x02') {
    __atomic(1);
    uVar1 = CCM0 & 0xfff;
    DP2 = DP2 & 0xfff7 | 8;
    CC3IC = 0x5e;
    P2 = P2 & 0xfff7;
    CC3 = param_2 + T1;
    __atomic(1);
    CCM0 = uVar1 | 0xd000;
    if ((param_2 < 0x8000) && ((ushort)(T1 - CC3) < 0x8000)) {
      __atomic(1);
      P2 = P2 | 8;
      CCM0 = uVar1;
    }
  }
  else if (param_1 == '\x03') {
    __atomic(1);
    DP2 = DP2 & 0xfffd | 2;
    CC1IC = 0x5f;
    P2 = P2 & 0xfffd;
    CC1 = param_2 + T1;
    __atomic(1);
    uVar1 = (CCM0 | 0xf0) & 0xff2f;
    CCM0 = uVar1 | 0xf0;
    if ((param_2 < 0x8000) && ((ushort)(T1 - CC1) < 0x8000)) {
      __atomic(1);
      CCM0 = uVar1 | 0xf0;
      P2 = P2 | 2;
    }
  }
  return;
}


/* ---- disassembly ----
09603e  mov [-r0],r8
096040  mov r8,r13
096042  mov r1,r12
096044  cmpb RL1,#0x0
096046  jmpr cc_EQ,0x09605c
096048  cmpb RL1,#0x1
09604a  jmpr cc_EQ,0x0960a8
09604c  cmpb RL1,#0x2
09604e  jmpa cc_EQ,0x0960f4
096052  cmpb RL1,#0x3
096054  jmpa cc_EQ,0x09613a
096058  jmpa cc_UC,0x09617e
09605c  LAB_09605c: mov 0xff78,#0x0
096060  atomic #0x1
096062  bfldl 0xff52,#0x0,#0xf
096066  extr #0x1
096068  bclr 0xffc2.0x0
09606a  bset 0xffc0.0x0
09606c  bset 0xffc2.0x0
09606e  mov 0xff78,#0x5c
096072  bclr 0xffc0.0x0
096074  mov r12,r8
096076  add r12,0xfe52
09607a  mov 0xfe80,r12
09607e  atomic #0x1
096080  bfldl 0xff52,#0xd,#0xf
096084  cmp r8,#0x8000
096088  jmpa cc_NC,0x09617e
09608c  mov r12,0xfe52
096090  sub r12,0xfe80
096094  cmp r12,#0x7fff
096098  jmpa cc_UGT,0x09617e
09609c  atomic #0x1
09609e  bfldl 0xff52,#0x0,#0xf
0960a2  bset 0xffc0.0x0
0960a4  jmpa cc_UC,0x09617e
0960a8  LAB_0960a8: mov 0xff7c,#0x0
0960ac  atomic #0x1
0960ae  bfldh 0xff52,#0xf,#0x0
0960b2  extr #0x1
0960b4  bclr 0xffc2.0x2
0960b6  bset 0xffc0.0x2
0960b8  bset 0xffc2.0x2
0960ba  mov 0xff7c,#0x5d
0960be  bclr 0xffc0.0x2
0960c0  mov r12,r8
0960c2  add r12,0xfe52
0960c6  mov 0xfe84,r12
0960ca  atomic #0x1
0960cc  bfldh 0xff52,#0xf,#0xd
0960d0  cmp r8,#0x8000
0960d4  jmpa cc_NC,0x09617e
0960d8  mov r12,0xfe52
0960dc  sub r12,0xfe84
0960e0  cmp r12,#0x7fff
0960e4  jmpa cc_UGT,0x09617e
0960e8  atomic #0x1
0960ea  bfldh 0xff52,#0xf,#0x0
0960ee  bset 0xffc0.0x2
0960f0  jmpa cc_UC,0x09617e
0960f4  LAB_0960f4: mov 0xff7e,#0x0
0960f8  atomic #0x1
0960fa  bfldh 0xff52,#0xf0,#0x0
0960fe  extr #0x1
096100  bclr 0xffc2.0x3
096102  bset 0xffc0.0x3
096104  bset 0xffc2.0x3
096106  mov 0xff7e,#0x5e
09610a  bclr 0xffc0.0x3
09610c  mov r12,r8
09610e  add r12,0xfe52
096112  mov 0xfe86,r12
096116  atomic #0x1
096118  bfldh 0xff52,#0xf0,#0xd0
09611c  cmp r8,#0x8000
096120  jmpr cc_NC,0x09617e
096122  mov r12,0xfe52
096126  sub r12,0xfe86
09612a  cmp r12,#0x7fff
09612e  jmpr cc_UGT,0x09617e
096130  atomic #0x1
096132  bfldh 0xff52,#0xf0,#0x0
096136  bset 0xffc0.0x3
096138  jmpr cc_UC,0x09617e
09613a  LAB_09613a: mov 0xff7a,#0x0
09613e  atomic #0x1
096140  bfldl 0xff52,#0x0,#0xf0
096144  extr #0x1
096146  bclr 0xffc2.0x1
096148  bset 0xffc0.0x1
09614a  bset 0xffc2.0x1
09614c  mov 0xff7a,#0x5f
096150  bclr 0xffc0.0x1
096152  mov r12,r8
096154  add r12,0xfe52
096158  mov 0xfe82,r12
09615c  atomic #0x1
09615e  bfldl 0xff52,#0xd0,#0xf0
096162  cmp r8,#0x8000
096166  jmpr cc_NC,0x09617e
096168  mov r12,0xfe52
09616c  sub r12,0xfe82
096170  cmp r12,#0x7fff
096174  jmpr cc_UGT,0x09617e
096176  atomic #0x1
096178  bfldl 0xff52,#0x0,#0xf0
09617c  bset 0xffc0.0x1
09617e  LAB_09617e: mov r8,[r0+]
096180  rets
*/
