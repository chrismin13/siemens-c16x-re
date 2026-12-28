// FUN_09d19e @ 09d19e  (16 bytes)

void FUN_09d19e(void)

{
  char cVar1;
  
  cVar1 = DAT_00e019;
  if (cVar1 != '\0') {
    DAT_00e019 = cVar1 + -1;
  }
  return;
}


/* ---- disassembly ----
09d19e  movb RL4,0xe019
09d1a2  cmpb RL4,#0x0
09d1a4  jmpr cc_ULE,0x09d1ac
09d1a6  subb RL4,#0x1
09d1a8  movb 0xe019,RL4
09d1ac  LAB_09d1ac: rets
*/
