// FUN_09d18e @ 09d18e  (16 bytes)

void FUN_09d18e(void)

{
  char cVar1;
  
  cVar1 = DAT_00e018;
  if (cVar1 != '\0') {
    DAT_00e018 = cVar1 + -1;
  }
  return;
}


/* ---- disassembly ----
09d18e  movb RL4,0xe018
09d192  cmpb RL4,#0x0
09d194  jmpr cc_ULE,0x09d19c
09d196  subb RL4,#0x1
09d198  movb 0xe018,RL4
09d19c  LAB_09d19c: rets
*/
