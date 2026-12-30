// can2_memcpy_loop @ 0e3b02  (10 bytes)

/* Near byte copy loop: copies R14 bytes from [R13] to [R12] (S75 09bf6a) */

void can2_memcpy_loop(ushort param_1,ushort param_2,short param_3)

{
  bool bVar1;
  ushort uVar2;
  
  while (bVar1 = param_3 != 0, param_3 = param_3 + -1, bVar1) {
    uVar2 = param_2 & 0x3fff;
    param_2 = param_2 + 1;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = *(undefined1 *)((uint3)uVar2 + 0xf0000);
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
