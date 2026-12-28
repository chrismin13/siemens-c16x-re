// nvm_store_pump_prime_cnt @ 0dea4a  (26 bytes)

/* write the extra-prime-seconds count 0xCBD5 to adaptive +0x116 via nvm_flash_write (0dfa30). From
   nvm_store_all (0df7d4) */

void nvm_store_pump_prime_cnt(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x116,v_nvm_blk_base_hi + (ushort)(0xfee9 < v_nvm_blk_base),
                  0xcbd5,1);
  return;
}


/* ---- disassembly ----
0dea4a  mov r12,0xe76e
0dea4e  mov r13,0xe770
0dea52  add r12,#0x116
0dea56  addc r13,#0x0
0dea58  mov r14,#0xcbd5
0dea5c  mov r15,#0x1
0dea5e  calls 0x0dfa30
0dea62  rets
*/
