// sys_ram_blk_csum_init @ 09ad02  (16 bytes)

/* Initializes v_ram_blk_csum (0xE776) = 0x539C - byte_sum(0xE780..0xE79F) */

void sys_ram_blk_csum_init(void)

{
  short sVar1;
  
  sVar1 = sys_ram_blk_sum();
  v_ram_blk_csum = 0x539c - sVar1;
  return;
}


/* ---- disassembly ----
09ad02  calls 0x09add2
09ad06  mov r5,#0x539c
09ad0a  sub r5,r4
09ad0c  mov 0xe776,r5
09ad10  rets
*/
