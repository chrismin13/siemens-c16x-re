// FUN_0a4acc @ 0a4acc  (28 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0a4acc(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  
  uVar1 = DAT_00e2c3;
  cVar3 = FUN_0a4a26(uVar1);
  if (cVar3 == '\0') {
    bVar2 = DAT_00e2c3;
    _DAT_00b84e = _DAT_00b84e | 0x8000U >> (ushort)bVar2;
  }
  return;
}


/* ---- disassembly ----
0a4acc  movbz r12,0xe2c3
0a4ad0  calls 0x0a4a26
0a4ad4  cmpb RL4,#0x0
0a4ad6  jmpr cc_NE,0x0a4ae6
0a4ad8  movbz r4,0xe2c3
0a4adc  mov r5,#0x8000
0a4ae0  shr r5,r4
0a4ae2  or 0xb84e,r5
0a4ae6  LAB_0a4ae6: rets
*/
