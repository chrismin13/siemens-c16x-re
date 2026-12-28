// sys_wdm_errcnt_dec @ 09a3c6  (20 bytes)

/* error counter [R12] -1 (to 0) */

void sys_wdm_errcnt_dec(ushort param_1)

{
  if (*(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) < 2) {
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0;
    return;
  }
  *(char *)((uint3)(param_1 & 0x3fff) + 0x70000) =
       *(char *)((uint3)(param_1 & 0x3fff) + 0x70000) + -1;
  return;
}


/* ---- disassembly ----
09a3c6  movb RL1,[r12]
09a3c8  cmpb RL1,#0x1
09a3ca  jmpr cc_ULE,0x09a3d4
09a3cc  movb RL1,[r12]
09a3ce  subb RL1,#0x1
09a3d0  movb [r12],RL1
09a3d2  rets
09a3d4  LAB_09a3d4: movb RL1,#0x0
09a3d6  movb [r12],RL1
09a3d8  rets
*/
