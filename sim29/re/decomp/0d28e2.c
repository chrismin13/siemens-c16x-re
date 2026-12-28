// FUN_0d28e2 @ 0d28e2  (18 bytes)

void FUN_0d28e2(void)

{
  char cVar1;
  
  cVar1 = DAT_00e072;
  if (cVar1 == '\0') {
    FUN_0a1086();
    FUN_0a6ac8();
  }
  return;
}


/* ---- disassembly ----
0d28e2  movb RL4,0xe072
0d28e6  cmpb RL4,#0x0
0d28e8  jmpr cc_NE,0x0d28f2
0d28ea  calls 0x0a1086
0d28ee  calls 0x0a6ac8
0d28f2  LAB_0d28f2: rets
*/
