// alt_mon_pwm_scale_10ms @ 09e576  (144 bytes)

/* WARNING: Removing unreachable block (ram,0x09e582) */
/* WARNING: Removing unreachable block (ram,0x09e5b6) */
/* 10 ms Q2 (task 0x2C 0d28f4) Smart Charge ALT_MON capture scaler: scales T1-tick averages
   v_alt_mon_high (0xF92C) & v_alt_mon_per (0xF92E) by 2/3 (0x5555>>15) into 0xE424/0xE426 (clamped
   0xF1DFA..0xF1DF8) */

ushort alt_mon_pwm_scale_10ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = v_alt_mon_high;
  uVar1 = v_alt_mon_high;
  v_alt_mon_high_4us =
       (ushort)((uint)uVar1 * 0x5555) >> 0xf | (short)((uint)uVar1 * 0x5555 >> 0x10) << 1;
  uVar2 = v_alt_mon_per;
  uVar1 = v_alt_mon_per;
  v_alt_mon_per_4us = (short)((uint)uVar1 * 0x5555 >> 0xf);
  uVar3 = 0;
  uVar1 = v_alt_mon_per_4us;
  if (DAT_0f1dfa <= uVar1) {
    uVar1 = v_alt_mon_per_4us;
    if (DAT_0f1df8 < uVar1) {
      v_alt_mon_per_4us = DAT_0f1df8;
      uVar3 = DAT_0f1df8;
    }
    return uVar3;
  }
  v_alt_mon_per_4us = DAT_0f1dfa;
  return DAT_0f1dfa;
}


/* ---- disassembly ----
09e576  mov r4,0xf92c
09e57a  mov r5,#0x0
09e57c  sub r4,#0x7ffe
09e580  subc r5,#0x1
09e582  jmpr cc_UGT,0x09e5a6
09e584  mov r4,0xf92c
09e588  mov r2,#0x5555
09e58c  mulu r4,r2
09e58e  mov r5,0xfe0c
09e592  mov r4,0xfe0e
09e596  mov r2,r5
09e598  shr r4,#0xf
09e59a  shr r5,#0xf
09e59c  shl r2,#0x1
09e59e  or r4,r2
09e5a0  mov 0xe424,r4
09e5a4  jmpr cc_UC,0x09e5aa
09e5a6  LAB_09e5a6: mov 0xe424,0xff1e
09e5aa  LAB_09e5aa: mov r4,0xf92e
09e5ae  mov r5,#0x0
09e5b0  sub r4,#0x7ffe
09e5b4  subc r5,#0x1
09e5b6  jmpr cc_UGT,0x09e5da
09e5b8  mov r4,0xf92e
09e5bc  mov r2,#0x5555
09e5c0  mulu r4,r2
09e5c2  mov r5,0xfe0c
09e5c6  mov r4,0xfe0e
09e5ca  mov r2,r5
09e5cc  shr r4,#0xf
09e5ce  shr r5,#0xf
09e5d0  shl r2,#0x1
09e5d2  or r4,r2
09e5d4  mov 0xe426,r4
09e5d8  jmpr cc_UC,0x09e5de
09e5da  LAB_09e5da: mov 0xe426,0xff1e
09e5de  LAB_09e5de: mov r4,0xe426
09e5e2  cmp r4,0x1dfa
09e5e6  jmpr cc_NC,0x09e5f2
09e5e8  mov r5,0x1dfa
09e5ec  mov 0xe426,r5
09e5f0  rets
09e5f2  LAB_09e5f2: mov r4,0xe426
09e5f6  cmp r4,0x1df8
09e5fa  jmpr cc_ULE,0x09e604
09e5fc  mov r5,0x1df8
09e600  mov 0xe426,r5
09e604  LAB_09e604: rets
*/
