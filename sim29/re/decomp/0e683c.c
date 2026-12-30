// inj_force_open @ 0e683c  (50 bytes)

/* Force injector R12 (0..3 -> P2.5/P2.6/P2.1/P2.4) open (pin low) if state 0xF557[i]==0x0E (S75
   0961e6) */

void inj_force_open(byte param_1)

{
  ushort uVar1;
  
  if ((&v_inj_cyl_state)[param_1] == '\x0e') {
    if (param_1 == 0) {
      uVar1 = P2;
      P2 = uVar1 & 0xffdf;
    }
    else {
      if (param_1 == 1) {
        uVar1 = P2;
        P2 = uVar1 & 0xffbf;
        return;
      }
      if (param_1 == 2) {
        uVar1 = P2;
        P2 = uVar1 & 0xfffd;
        return;
      }
      if (param_1 == 3) {
        uVar1 = P2;
        P2 = uVar1 & 0xffef;
        return;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0e683c  mov r4,r12
0e683e  movbz r4,RL4
0e6840  movb RL5,[r4+#0xf557]
0e6844  cmpb RL5,#0xe
0e6848  jmpr cc_NE,0x0e686c
0e684a  mov r4,r12
0e684c  cmpb RL4,#0x0
0e684e  jmpr cc_EQ,0x0e686a
0e6850  cmpb RL4,#0x1
0e6852  jmpr cc_EQ,0x0e685e
0e6854  cmpb RL4,#0x2
0e6856  jmpr cc_EQ,0x0e6862
0e6858  cmpb RL4,#0x3
0e685a  jmpr cc_EQ,0x0e6866
0e685c  jmpr cc_UC,0x0e686c
0e685e  LAB_0e685e: bclr 0xffc0.0x6
0e6860  rets
0e6862  LAB_0e6862: bclr 0xffc0.0x1
0e6864  rets
0e6866  LAB_0e6866: bclr 0xffc0.0x4
0e6868  rets
0e686a  LAB_0e686a: bclr 0xffc0.0x5
0e686c  LAB_0e686c: rets
*/
