// can_memcpy_loop @ 0997d0  (10 bytes)

/* byte copy loop dst R12, src R13, count R14 (entry at 0x997CC is the jump) */

void can_memcpy_loop(ushort param_1,ushort param_2,short param_3)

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
0997cc  LAB_0997cc: movb [r12],[r13+]
0997ce  add r12,#0x1
0997d0  cmpd1 r14,#0x0
0997d2  jmpr cc_NE,0x0997cc
0997d4  rets
*/
