// sys_ram_csum_write_u8 @ 09aa26  (24 bytes)

/* Writes byte R13 to [R12] inside protected warm-RAM block 0xE780..0xE79F and updates running byte
   checksum v_ram_blk_csum 0xE776 += old - new */

void sys_ram_csum_write_u8(ushort param_1,byte param_2)

{
  short sVar1;
  
  sVar1 = v_ram_blk_csum;
  v_ram_blk_csum =
       ((ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000) + sVar1) - (ushort)param_2;
  *(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000) = param_2;
  return;
}


/* ---- disassembly ----
09aa26  movb RL4,[r12]
09aa28  movbz r4,RL4
09aa2a  add r4,0xe776
09aa2e  mov r5,r13
09aa30  movbz r5,RL5
09aa32  sub r4,r5
09aa34  mov 0xe776,r4
09aa38  mov r4,r13
09aa3a  movb [r12],RL4
09aa3c  rets
*/
