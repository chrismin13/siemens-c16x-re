// sys_config_write @ 0d3ed0  (26 bytes)

/* Writes the 2 bytes of the equipment setting (0xCBBD/0xCBBE: gearbox type, clutch switch and so
   on) back to the settings flash at block base 0xE76E + 0x9E through 0dfa30; called from 0df938.
   Read back at start by 0d3cdc */

void sys_config_write(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x9e,v_nvm_blk_base_hi + (ushort)(0xff61 < v_nvm_blk_base),0xcbbd
                  ,2);
  return;
}


/* ---- disassembly ----
0d3ed0  mov r12,0xe76e
0d3ed4  mov r13,0xe770
0d3ed8  add r12,#0x9e
0d3edc  addc r13,#0x0
0d3ede  mov r14,#0xcbbd
0d3ee2  mov r15,#0x2
0d3ee4  calls 0x0dfa30
0d3ee8  rets
*/
