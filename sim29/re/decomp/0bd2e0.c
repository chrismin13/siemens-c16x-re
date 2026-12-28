// FUN_0bd2e0 @ 0bd2e0  (94 bytes)

void FUN_0bd2e0(void)

{
  char cVar1;
  
  cVar1 = DAT_00cb7e;
  if (cVar1 == '\0') {
    DAT_00cdaa = 0xcc6c;
    DAT_00cdac = 0xcb7e;
    FUN_0b98e2(0x6eee);
    FUN_0bcf58();
    FUN_0ba1f6(0x6f00);
    FUN_0b8e5e(0x6e9e);
    FUN_0b94c4(0x6ece);
    FUN_0b937a();
    FUN_0bc2b2(0x6f7c);
    FUN_0bcd42();
    if (DAT_002253 != '\0') {
      FUN_0bb5f0(0x6f48);
    }
  }
  return;
}


/* ---- disassembly ----
0bd2e0  movb RL4,0xcb7e
0bd2e4  cmpb RL4,#0x0
0bd2e6  jmpr cc_NE,0x0bd33c
0bd2e8  mov r4,#0xcc6c
0bd2ec  mov 0xcdaa,r4
0bd2f0  mov r5,#0xcb7e
0bd2f4  mov 0xcdac,r5
0bd2f8  mov r12,#0x6eee
0bd2fc  calls 0x0b98e2
0bd300  calls 0x0bcf58
0bd304  mov r12,#0x6f00
0bd308  calls 0x0ba1f6
0bd30c  mov r12,#0x6e9e
0bd310  calls 0x0b8e5e
0bd314  mov r12,#0x6ece
0bd318  calls 0x0b94c4
0bd31c  calls 0x0b937a
0bd320  mov r12,#0x6f7c
0bd324  calls 0x0bc2b2
0bd328  calls 0x0bcd42
0bd32c  movb RL4,0x2253
0bd330  cmpb RL4,#0x0
0bd332  jmpr cc_EQ,0x0bd33c
0bd334  mov r12,#0x6f48
0bd338  calls 0x0bb5f0
0bd33c  LAB_0bd33c: rets
*/
