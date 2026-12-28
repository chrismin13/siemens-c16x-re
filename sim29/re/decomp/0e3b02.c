// FUN_0e3b02 @ 0e3b02  (10 bytes)

void FUN_0e3b02(ushort param_1,ushort param_2,short param_3)

{
  bool bVar1;
  undefined1 *puVar2;
  
  while (bVar1 = param_3 != 0, param_3 = param_3 + -1, bVar1) {
    puVar2 = (undefined1 *)(uint3)param_2;
    param_2 = param_2 + 1;
    *(undefined1 *)(uint3)param_1 = *puVar2;
    param_1 = param_1 + 1;
  }
  return;
}


/* ---- disassembly ----
0e3afe  LAB_0e3afe: movb [r12],[r13+]
0e3b00  add r12,#0x1
0e3b02  cmpd1 r14,#0x0
0e3b04  jmpr cc_NE,0x0e3afe
0e3b06  rets
*/
