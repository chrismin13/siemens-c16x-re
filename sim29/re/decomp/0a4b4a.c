// FUN_0a4b4a @ 0a4b4a  (38 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0a4b4a(void)

{
  char cVar1;
  short sVar2;
  
  if (_DAT_00b84e != 0) {
    sVar2 = 0;
    if (_DAT_00b84e != 0) {
      sVar2 = LZCOUNT(_DAT_00b84e);
    }
    cVar1 = FUN_0a4a26(sVar2);
    if (cVar1 != '\0') {
      sVar2 = 0;
      if (_DAT_00b84e != 0) {
        sVar2 = LZCOUNT(_DAT_00b84e);
      }
      _DAT_00b84e = _DAT_00b84e & ~(0x8000U >> sVar2);
    }
  }
  return;
}


/* ---- disassembly ----
0a4b4a  mov r4,0xb84e
0a4b4e  cmp r4,#0x0
0a4b50  jmpr cc_EQ,0x0a4b6e
0a4b52  prior r12,r4
0a4b54  calls 0x0a4a26
0a4b58  cmpb RL4,#0x0
0a4b5a  jmpr cc_EQ,0x0a4b6e
0a4b5c  mov r5,0xb84e
0a4b60  prior r4,r5
0a4b62  mov r2,#0x8000
0a4b66  shr r2,r4
0a4b68  cpl r2
0a4b6a  and 0xb84e,r2
0a4b6e  LAB_0a4b6e: rets
*/
