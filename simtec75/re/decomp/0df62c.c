// nvm_store_tq_mon_cnt @ 0df62c  (26 bytes)

/* write the torque-monitor pre-limit counter 0xE52E to adaptive +0x54E via nvm_flash_write
   (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_tq_mon_cnt(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x54e,v_nvm_blk_base_hi + (ushort)(0xfab1 < v_nvm_blk_base),
                  0xe52e,2);
  return;
}


/* ---- disassembly ----
0df62c  mov r12,0xe76e
0df630  mov r13,0xe770
0df634  add r12,#0x54e
0df638  addc r13,#0x0
0df63a  mov r14,#0xe52e
0df63e  mov r15,#0x2
0df640  calls 0x0dfa30
0df644  rets
*/
