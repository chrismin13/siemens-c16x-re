// can2_memcpy_loop @ 09bf6a  (10 bytes)

/* byte copy loop (entry 0x9BF66) */

void can2_memcpy_loop(ushort param_1,ushort param_2,short param_3)

{
  bool bVar1;
  ushort uVar2;
  
  while (bVar1 = param_3 != 0, param_3 = param_3 + -1, bVar1) {
    uVar2 = param_2 & 0x3fff;
    param_2 = param_2 + 1;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = *(undefined1 *)((uint3)uVar2 + 0x70000);
    param_1 = param_1 + 1;
  }
  return;
}


/* ---- disassembly ----
09bf66  LAB_09bf66: movb [r12],[r13+]
09bf68  add r12,#0x1
09bf6a  cmpd1 r14,#0x0
09bf6c  jmpr cc_NE,0x09bf66
09bf6e  rets
*/
