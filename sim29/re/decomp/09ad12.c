// sys_ram_blk_clear @ 09ad12  (26 bytes)

/* Zeroes 32-byte checksummed warm-RAM block 0xE780..0xE79F and invalidates v_ram_blk_csum
   0xE776=0xFFFF */

void sys_ram_blk_clear(void)

{
  ushort uVar1;
  
  for (uVar1 = 0xe780; uVar1 < 0xe79f; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
  }
  v_ram_blk_csum = 0xffff;
  return;
}


/* ---- disassembly ----
09ad12  mov r12,#0xe780
09ad16  jmpr cc_UC,0x09ad20
09ad18  LAB_09ad18: mov r4,#0x0
09ad1a  mov r5,r12
09ad1c  add r12,#0x2
09ad1e  mov [r5],r4
09ad20  LAB_09ad20: cmp r12,#0xe79e
09ad24  jmpr cc_ULE,0x09ad18
09ad26  mov 0xe776,0xff1e
09ad2a  rets
*/
