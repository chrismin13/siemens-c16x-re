// FUN_09ad02 @ 09ad02  (16 bytes)

void FUN_09ad02(void)

{
  short sVar1;
  
  sVar1 = FUN_09add2();
  DAT_00e776 = 0x539c - sVar1;
  return;
}


/* ---- disassembly ----
09ad02  calls 0x09add2
09ad06  mov r5,#0x539c
09ad0a  sub r5,r4
09ad0c  mov 0xe776,r5
09ad10  rets
*/
