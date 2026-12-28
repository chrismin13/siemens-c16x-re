// FUN_0a9b40 @ 0a9b40  (18 bytes)

void FUN_0a9b40(void)

{
  short sVar1;
  
  sVar1 = DAT_00ca28;
  if (sVar1 != -1) {
    DAT_00ca28 = sVar1 + 1;
  }
  return;
}


/* ---- disassembly ----
0a9b40  mov r4,0xca28
0a9b44  cmp r4,#0xffff
0a9b48  jmpr cc_NC,0x0a9b50
0a9b4a  add r4,#0x1
0a9b4c  mov 0xca28,r4
0a9b50  LAB_0a9b50: rets
*/
