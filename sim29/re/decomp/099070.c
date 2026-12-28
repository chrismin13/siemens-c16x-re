// FUN_099070 @ 099070  (10 bytes)

short FUN_099070(ushort param_1,ushort param_2)

{
  short sVar1;
  
  sVar1 = param_1 - param_2;
  if (param_1 < param_2) {
    sVar1 = -sVar1;
  }
  return sVar1;
}


/* ---- disassembly ----
099070  sub r12,r13
099072  jmpr cc_NC,0x099076
099074  neg r12
099076  LAB_099076: mov r4,r12
099078  rets
*/
