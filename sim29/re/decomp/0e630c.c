// ign_force_off @ 0e630c  (52 bytes)

/* Force wasted-spark coil R12 (0=CC12/P2.12, 1=CC13/P2.13) off: disables CCxIC, CCM3 mode 0, drives
   pin low (S75 095e76) */

void ign_force_off(char param_1)

{
  ushort uVar1;
  
  if (param_1 == '\0') {
    __atomic(1);
    uVar1 = CC12IC;
    CC12IC = uVar1 | 0xff;
    uVar1 = CCM3;
    CCM3 = uVar1 | 0xf;
    uVar1 = DP2;
    DP2 = uVar1 & 0xefff;
    uVar1 = P2;
    P2 = uVar1 & 0xefff;
    uVar1 = DP2;
    DP2 = uVar1 | 0x1000;
  }
  else if (param_1 == '\x01') {
    __atomic(1);
    uVar1 = CC13IC;
    CC13IC = uVar1 | 0xff;
    uVar1 = CCM3;
    CCM3 = uVar1 | 0xf0;
    uVar1 = DP2;
    DP2 = uVar1 & 0xdfff;
    uVar1 = P2;
    P2 = uVar1 & 0xdfff;
    uVar1 = DP2;
    DP2 = uVar1 | 0x2000;
    return;
  }
  return;
}


/* ---- disassembly ----
0e630c  mov r4,r12
0e630e  cmpb RL4,#0x0
0e6310  jmpr cc_EQ,0x0e632c
0e6312  cmpb RL4,#0x1
0e6314  jmpr cc_EQ,0x0e6318
0e6316  jmpr cc_UC,0x0e633e
0e6318  LAB_0e6318: atomic #0x1
0e631a  bfldl 0xff92,#0x0,#0xff
0e631e  bfldl 0xff58,#0x0,#0xf0
0e6322  extr #0x1
0e6324  bclr 0xffc2.0xd
0e6326  bclr 0xffc0.0xd
0e6328  bset 0xffc2.0xd
0e632a  rets
0e632c  LAB_0e632c: atomic #0x1
0e632e  bfldl 0xff90,#0x0,#0xff
0e6332  bfldl 0xff58,#0x0,#0xf
0e6336  extr #0x1
0e6338  bclr 0xffc2.0xc
0e633a  bclr 0xffc0.0xc
0e633c  bset 0xffc2.0xc
0e633e  LAB_0e633e: rets
*/
