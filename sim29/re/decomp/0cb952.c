// misf_test_ign_cut_set @ 0cb952  (124 bytes)

/* Sets per-cylinder wasted-spark ignition-cut masks 0xF6CC/0xF6CE from 0xF6D0 when 0xF226D!=0
   (called by 0cb64e) */

void misf_test_ign_cut_set(ushort param_1)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  
  for (sVar3 = (ushort)DAT_00f3f3 - (param_1 & 0xff); sVar3 < 0; sVar3 = sVar3 + 4) {
  }
  uVar4 = 1 << sVar3;
  if (DAT_0f226d == '\0') {
    DAT_00f6ce = 0;
    DAT_00f6cc = 0;
  }
  else {
    uVar1 = DAT_00f6d0;
    uVar1 = 1 << (param_1 & 0xff) & uVar1;
    if (uVar1 == 0) {
      uVar2 = DAT_00f6ce;
      DAT_00f6ce = uVar2 & ~uVar4;
    }
    else {
      uVar2 = DAT_00f6ce;
      DAT_00f6ce = uVar2 | uVar4;
    }
    if (uVar4 >> 2 != 0) {
      uVar4 = uVar4 >> 2;
    }
    if (uVar1 == 0) {
      uVar1 = DAT_00f6cc;
      DAT_00f6cc = uVar1 & ~uVar4;
    }
    else {
      uVar1 = DAT_00f6cc;
      DAT_00f6cc = uVar1 | uVar4;
    }
  }
  uVar4 = v_ign_coil_cut_lat;
  sVar3 = DAT_00f6cc;
  v_ign_coil_cut_lat = uVar4 & 0xff | sVar3 << 8;
  return;
}


/* ---- disassembly ----
0cb952  movbz r13,0xf3f3
0cb956  mov r4,r12
0cb958  movbz r4,RL4
0cb95a  sub r13,r4
0cb95c  jmpr cc_UC,0x0cb960
0cb95e  LAB_0cb95e: add r13,#0x4
0cb960  LAB_0cb960: mov r4,r13
0cb962  cmp r4,#0x0
0cb964  jmpr cc_SLT,0x0cb95e
0cb966  mov r4,#0x1
0cb968  shl r4,r13
0cb96a  mov r13,r4
0cb96c  movb RL4,0x226d
0cb970  cmpb RL4,#0x0
0cb972  jmpr cc_EQ,0x0cb9b0
0cb974  mov r5,r12
0cb976  movbz r4,RL5
0cb978  mov r14,#0x1
0cb97a  shl r14,r4
0cb97c  and r14,0xf6d0
0cb980  cmp r14,#0x0
0cb982  jmpr cc_EQ,0x0cb98a
0cb984  or 0xf6ce,r13
0cb988  jmpr cc_UC,0x0cb992
0cb98a  LAB_0cb98a: mov r4,r13
0cb98c  cpl r4
0cb98e  and 0xf6ce,r4
0cb992  LAB_0cb992: mov r4,r13
0cb994  shr r4,#0x2
0cb996  cmp r4,#0x0
0cb998  jmpr cc_EQ,0x0cb99c
0cb99a  shr r13,#0x2
0cb99c  LAB_0cb99c: cmp r14,#0x0
0cb99e  jmpr cc_EQ,0x0cb9a6
0cb9a0  or 0xf6cc,r13
0cb9a4  jmpr cc_UC,0x0cb9b8
0cb9a6  LAB_0cb9a6: mov r4,r13
0cb9a8  cpl r4
0cb9aa  and 0xf6cc,r4
0cb9ae  jmpr cc_UC,0x0cb9b8
0cb9b0  LAB_0cb9b0: mov 0xf6ce,0xff1c
0cb9b4  mov 0xf6cc,0xff1c
0cb9b8  LAB_0cb9b8: mov r4,0xfdcc
0cb9bc  and r4,#0xff
0cb9c0  mov r5,0xf6cc
0cb9c4  shl r5,#0x8
0cb9c6  or r4,r5
0cb9c8  mov 0xfdcc,r4
0cb9cc  rets
*/
