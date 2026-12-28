// FUN_09c35c @ 09c35c  (12 bytes)

void FUN_09c35c(ushort param_1,ushort param_2,short param_3)

{
  bool bVar1;
  
  while (bVar1 = param_3 != 0, param_3 = param_3 + -1, bVar1) {
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000);
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
  }
  return;
}


/* ---- disassembly ----
09c356  LAB_09c356: movb [r12],[r13]
09c358  add r12,#0x1
09c35a  add r13,#0x1
09c35c  cmpd1 r14,#0x0
09c35e  jmpr cc_NE,0x09c356
09c360  rets
*/
