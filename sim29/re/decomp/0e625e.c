// ign_test_pulse @ 0e625e  (174 bytes)

/* Single wasted-spark coil test pulse: R12=0 (CC12/P2.12) or 1 (CC13/P2.13), sets dwell 0x5B2 T1
   ticks (3.89 ms @ 375 kHz) when engine stopped (0xFDD4.10==0) (S75 095d32) */

void ign_test_pulse(byte param_1)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  
  uVar2 = v_crk_sync_flags;
  if ((uVar2 & 0x400) == 0) {
    (&v_ign_coil14_state)[param_1] = 0x12;
    if (param_1 == 0) {
      __atomic(1);
      uVar2 = CC12IC;
      CC12IC = uVar2 | 0xff;
      uVar2 = CCM3;
      CCM3 = uVar2 | 0xf;
      uVar2 = DP2;
      DP2 = uVar2 & 0xefff;
      uVar2 = P2;
      P2 = uVar2 & 0xefff;
      uVar2 = DP2;
      DP2 = uVar2 | 0x1000;
      uVar2 = CC12IC;
      CC12IC = uVar2 & 0xff99 | 0xff;
      uVar2 = P2;
      P2 = uVar2 | 0x1000;
      uVar3 = T1;
      DAT_00f8a8 = uVar3;
      sVar1 = DAT_00f8a8;
      CC12 = sVar1 + 0x5b2;
      uVar3 = CC12;
      DAT_00f8aa = uVar3;
      __atomic(1);
      uVar2 = CCM3;
      CCM3 = uVar2 & 0xfff2 | 0xf;
      sVar1 = T1;
      sVar4 = CC12;
      if ((ushort)(sVar1 - sVar4) < 0x8000) {
        uVar2 = CCM3;
        CCM3 = uVar2 | 0xf;
        uVar2 = P2;
        P2 = uVar2 & 0xefff;
      }
    }
    else if (param_1 == 1) {
      __atomic(1);
      uVar2 = CC13IC;
      CC13IC = uVar2 | 0xff;
      uVar2 = CCM3;
      CCM3 = uVar2 | 0xf0;
      uVar2 = DP2;
      DP2 = uVar2 & 0xdfff;
      uVar2 = P2;
      P2 = uVar2 & 0xdfff;
      uVar2 = DP2;
      DP2 = uVar2 | 0x2000;
      uVar2 = CC13IC;
      CC13IC = uVar2 & 0xff98 | 0xff;
      uVar2 = P2;
      P2 = uVar2 | 0x2000;
      uVar3 = T1;
      DAT_00f8ae = uVar3;
      sVar1 = DAT_00f8ae;
      CC13 = sVar1 + 0x5b2;
      uVar3 = CC13;
      DAT_00f8b0 = uVar3;
      __atomic(1);
      uVar2 = CCM3;
      CCM3 = uVar2 & 0xff2f | 0xf0;
      sVar1 = T1;
      sVar4 = CC13;
      if ((ushort)(sVar1 - sVar4) < 0x8000) {
        uVar2 = CCM3;
        CCM3 = uVar2 | 0xf0;
        uVar2 = P2;
        P2 = uVar2 & 0xdfff;
        return;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0e625e  jb 0xfdd4.0xa,0x0e630a
0e6262  movb RL4,#0x12
0e6266  mov r5,r12
0e6268  movbz r5,RL5
0e626a  movb [r5+#0xf53a],RL4
0e626e  mov r4,r12
0e6270  cmpb RL4,#0x0
0e6272  jmpr cc_EQ,0x0e627a
0e6274  cmpb RL4,#0x1
0e6276  jmpr cc_EQ,0x0e62bc
0e6278  jmpr cc_UC,0x0e630a
0e627a  LAB_0e627a: atomic #0x1
0e627c  bfldl 0xff90,#0x0,#0xff
0e6280  bfldl 0xff58,#0x0,#0xf
0e6284  extr #0x1
0e6286  bclr 0xffc2.0xc
0e6288  bclr 0xffc0.0xc
0e628a  bset 0xffc2.0xc
0e628c  bfldl 0xff90,#0x66,#0xff
0e6290  bset 0xffc0.0xc
0e6292  mov 0xf8a8,0xfe52
0e6296  mov r4,0xf8a8
0e629a  add r4,#0x5b2
0e629e  mov 0xfe98,r4
0e62a2  mov 0xf8aa,0xfe98
0e62a6  atomic #0x1
0e62a8  bfldl 0xff58,#0xd,#0xf
0e62ac  mov r4,0xfe52
0e62b0  sub r4,0xfe98
0e62b4  cmp r4,#0x7fff
0e62b8  jmpr cc_UGT,0x0e630a
0e62ba  jmpr cc_UC,0x0e6304
0e62bc  LAB_0e62bc: atomic #0x1
0e62be  bfldl 0xff92,#0x0,#0xff
0e62c2  bfldl 0xff58,#0x0,#0xf0
0e62c6  extr #0x1
0e62c8  bclr 0xffc2.0xd
0e62ca  bclr 0xffc0.0xd
0e62cc  bset 0xffc2.0xd
0e62ce  bfldl 0xff92,#0x67,#0xff
0e62d2  bset 0xffc0.0xd
0e62d4  mov 0xf8ae,0xfe52
0e62d8  mov r4,0xf8ae
0e62dc  add r4,#0x5b2
0e62e0  mov 0xfe9a,r4
0e62e4  mov 0xf8b0,0xfe9a
0e62e8  atomic #0x1
0e62ea  bfldl 0xff58,#0xd0,#0xf0
0e62ee  mov r4,0xfe52
0e62f2  sub r4,0xfe9a
0e62f6  cmp r4,#0x7fff
0e62fa  jmpr cc_UGT,0x0e630a
0e62fc  bfldl 0xff58,#0x0,#0xf0
0e6300  bclr 0xffc0.0xd
0e6302  rets
0e6304  LAB_0e6304: bfldl 0xff58,#0x0,#0xf
0e6308  bclr 0xffc0.0xc
0e630a  LAB_0e630a: rets
*/
