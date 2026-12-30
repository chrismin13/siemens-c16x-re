// sys_ram_blk_sum @ 09add2  (24 bytes)

/* Computes 16-bit unsigned byte sum over protected warm-RAM block 0xE780..0xE79F */

short sys_ram_blk_sum(void)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = 0;
  for (uVar2 = 0xe780; uVar2 < 0xe7a0; uVar2 = uVar2 + 1) {
    sVar1 = sVar1 + (ushort)*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
  }
  return sVar1;
}


/* ---- disassembly ----
09add2  mov r12,#0x0
09add4  mov r13,#0xe780
09add8  jmpr cc_UC,0x09ade0
09adda  LAB_09adda: movb RL4,[r13+]
09addc  movbz r4,RL4
09adde  add r12,r4
09ade0  LAB_09ade0: cmp r13,#0xe79f
09ade4  jmpr cc_ULE,0x09adda
09ade6  mov r4,r12
09ade8  rets
*/
