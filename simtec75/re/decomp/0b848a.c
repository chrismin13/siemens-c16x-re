// nvm_vin_write @ 0b848a  (28 bytes)

/* writes 0xC8A2[17] to adaptive block +0xA6 (base 0xE76E) via nvm_flash_write (0dfa30). Called from
   nvm_store_all (0df7d4) */

void nvm_vin_write(void)

{
  nvm_flash_write(v_nvm_blk_base + 0xa6,v_nvm_blk_base_hi + (ushort)(0xff59 < v_nvm_blk_base),0xc8a2
                  ,0x11);
  return;
}


/* ---- disassembly ----
0b848a  mov r12,0xe76e
0b848e  mov r13,0xe770
0b8492  add r12,#0xa6
0b8496  addc r13,#0x0
0b8498  mov r14,#0xc8a2
0b849c  mov r15,#0x11
0b84a0  calls 0x0dfa30
0b84a4  rets
*/
