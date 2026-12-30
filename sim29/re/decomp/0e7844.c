// sys_wdm_err_heal @ 0e7844  (20 bytes)

/* Decrements error counter byte [R12] by 1 (clamped at 0) on good WDM cycle */

void sys_wdm_err_heal(ushort param_1)

{
  if (*(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000) < 2) {
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = 0;
    return;
  }
  *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) =
       *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) + -1;
  return;
}


/* ---- disassembly ----
0e7844  movb RL4,[r12]
0e7846  cmpb RL4,#0x1
0e7848  jmpr cc_ULE,0x0e7852
0e784a  movb RL4,[r12]
0e784c  subb RL4,#0x1
0e784e  movb [r12],RL4
0e7850  rets
0e7852  LAB_0e7852: movb RL4,#0x0
0e7854  movb [r12],RL4
0e7856  rets
*/
