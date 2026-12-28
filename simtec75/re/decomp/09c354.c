// can2_memcpy_b @ 09c354  (2 bytes)

/* GAP function: byte copy R12 <- R13, R14 bytes */

void can2_memcpy_b(ushort param_1,ushort param_2,short param_3)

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
09c354  jmpr cc_UC,0x09c35c
*/
