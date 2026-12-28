// FUN_0bcfd2 @ 0bcfd2  (162 bytes)

void FUN_0bcfd2(void)

{
  char cVar1;
  
  FUN_0b8348();
  FUN_0d4d2e();
  FUN_0bbbea();
  FUN_0bb202();
  FUN_0bd3be();
  FUN_0b85e4();
  cVar1 = DAT_00cb7e;
  if (cVar1 == '\0') {
    DAT_00cdaa = 0xcc6c;
    DAT_00cdac = 0xcb7e;
    FUN_0bb58e();
    FUN_0ba0fc();
    FUN_0b8e24();
    FUN_0b94b6(0x6ece);
    FUN_0bbfd2(0x6f7c);
    FUN_0b9358();
    FUN_0b97d0(0x6eee);
    FUN_0bb784();
  }
  cVar1 = DAT_00cc94;
  if (cVar1 == '\0') {
    DAT_00cdaa = 0xcd82;
    DAT_00cdac = 0xcc94;
    FUN_0bb58e();
    FUN_0ba0fc();
    FUN_0b8e24();
    FUN_0b94b6(0x6ed2);
    FUN_0bbfd2(0x6f8e);
    FUN_0b9358();
    FUN_0b97d0(0x6ef2);
    FUN_0bb784();
  }
  return;
}


/* ---- disassembly ----
0bcfd2  calls 0x0b8348
0bcfd6  calls 0x0d4d2e
0bcfda  calls 0x0bbbea
0bcfde  calls 0x0bb202
0bcfe2  calls 0x0bd3be
0bcfe6  calls 0x0b85e4
0bcfea  movb RL4,0xcb7e
0bcfee  cmpb RL4,#0x0
0bcff0  jmpr cc_NE,0x0bd02e
0bcff2  mov r4,#0xcc6c
0bcff6  mov 0xcdaa,r4
0bcffa  mov r5,#0xcb7e
0bcffe  mov 0xcdac,r5
0bd002  calls 0x0bb58e
0bd006  calls 0x0ba0fc
0bd00a  calls 0x0b8e24
0bd00e  mov r12,#0x6ece
0bd012  calls 0x0b94b6
0bd016  mov r12,#0x6f7c
0bd01a  calls 0x0bbfd2
0bd01e  calls 0x0b9358
0bd022  mov r12,#0x6eee
0bd026  calls 0x0b97d0
0bd02a  calls 0x0bb784
0bd02e  LAB_0bd02e: movb RL4,0xcc94
0bd032  cmpb RL4,#0x0
0bd034  jmpr cc_NE,0x0bd072
0bd036  mov r4,#0xcd82
0bd03a  mov 0xcdaa,r4
0bd03e  mov r5,#0xcc94
0bd042  mov 0xcdac,r5
0bd046  calls 0x0bb58e
0bd04a  calls 0x0ba0fc
0bd04e  calls 0x0b8e24
0bd052  mov r12,#0x6ed2
0bd056  calls 0x0b94b6
0bd05a  mov r12,#0x6f8e
0bd05e  calls 0x0bbfd2
0bd062  calls 0x0b9358
0bd066  mov r12,#0x6ef2
0bd06a  calls 0x0b97d0
0bd06e  calls 0x0bb784
0bd072  LAB_0bd072: rets
*/
