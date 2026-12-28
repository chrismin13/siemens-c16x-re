// FUN_0bd144 @ 0bd144  (66 bytes)

void FUN_0bd144(void)

{
  char cVar1;
  short sVar2;
  
  sVar2 = DAT_00cdae;
  DAT_00cdae = sVar2 + 1;
  cVar1 = DAT_00cb7e;
  if (cVar1 == '\0') {
    DAT_00cdaa = 0xcc6c;
    DAT_00cdac = 0xcb7e;
    FUN_0bc636();
  }
  cVar1 = DAT_00cc94;
  if (cVar1 == '\0') {
    DAT_00cdaa = 0xcd82;
    DAT_00cdac = 0xcc94;
    FUN_0bcb84();
    FUN_0bc636();
  }
  return;
}


/* ---- disassembly ----
0bd144  sub 0xcdae,0xff1e
0bd148  movb RL4,0xcb7e
0bd14c  cmpb RL4,#0x0
0bd14e  jmpr cc_NE,0x0bd164
0bd150  mov r4,#0xcc6c
0bd154  mov 0xcdaa,r4
0bd158  mov r5,#0xcb7e
0bd15c  mov 0xcdac,r5
0bd160  calls 0x0bc636
0bd164  LAB_0bd164: movb RL4,0xcc94
0bd168  cmpb RL4,#0x0
0bd16a  jmpr cc_NE,0x0bd184
0bd16c  mov r4,#0xcd82
0bd170  mov 0xcdaa,r4
0bd174  mov r5,#0xcc94
0bd178  mov 0xcdac,r5
0bd17c  calls 0x0bcb84
0bd180  calls 0x0bc636
0bd184  LAB_0bd184: rets
*/
