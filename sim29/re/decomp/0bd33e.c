// FUN_0bd33e @ 0bd33e  (94 bytes)

void FUN_0bd33e(void)

{
  char cVar1;
  
  cVar1 = DAT_00cc94;
  if (cVar1 == '\0') {
    DAT_00cdaa = 0xcd82;
    DAT_00cdac = 0xcc94;
    FUN_0b98e2(0x6ef2);
    FUN_0bcf58();
    FUN_0ba1f6(0x6f24);
    FUN_0b8e5e(0x6ea6);
    FUN_0b94c4(0x6ed2);
    FUN_0b937a();
    FUN_0bc2b2(0x6f8e);
    FUN_0bcd42();
    if (DAT_002253 != '\0') {
      FUN_0bb5f0(0x6f4c);
    }
  }
  return;
}


/* ---- disassembly ----
0bd33e  movb RL4,0xcc94
0bd342  cmpb RL4,#0x0
0bd344  jmpr cc_NE,0x0bd39a
0bd346  mov r4,#0xcd82
0bd34a  mov 0xcdaa,r4
0bd34e  mov r5,#0xcc94
0bd352  mov 0xcdac,r5
0bd356  mov r12,#0x6ef2
0bd35a  calls 0x0b98e2
0bd35e  calls 0x0bcf58
0bd362  mov r12,#0x6f24
0bd366  calls 0x0ba1f6
0bd36a  mov r12,#0x6ea6
0bd36e  calls 0x0b8e5e
0bd372  mov r12,#0x6ed2
0bd376  calls 0x0b94c4
0bd37a  calls 0x0b937a
0bd37e  mov r12,#0x6f8e
0bd382  calls 0x0bc2b2
0bd386  calls 0x0bcd42
0bd38a  movb RL4,0x2253
0bd38e  cmpb RL4,#0x0
0bd390  jmpr cc_EQ,0x0bd39a
0bd392  mov r12,#0x6f4c
0bd396  calls 0x0bb5f0
0bd39a  LAB_0bd39a: rets
*/
