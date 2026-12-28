// nvm_vmax_write @ 0b8558  (60 bytes)

/* writes 0xC8B7 and its complement to adaptive block +0x114 / +0x115 via nvm_flash_write (0dfa30).
   From nvm_store_all (0df7d4) */

void nvm_vmax_write(void)

{
  undefined1 auStack_2 [2];
  
  nvm_flash_write(v_nvm_blk_base + 0x114,v_nvm_blk_base_hi + (ushort)(0xfeeb < v_nvm_blk_base),
                  0xc8b7,1);
  nvm_flash_write(v_nvm_blk_base + 0x115,v_nvm_blk_base_hi + (ushort)(0xfeea < v_nvm_blk_base),
                  auStack_2,1);
  return;
}


/* ---- disassembly ----
0b8558  sub r0,#0x2
0b855a  movb RL1,0xc8b7
0b855e  cplb RL1
0b8560  movb [r0],RL1
0b8562  mov r12,0xe76e
0b8566  mov r13,0xe770
0b856a  add r12,#0x114
0b856e  addc r13,#0x0
0b8570  mov r14,#0xc8b7
0b8574  mov r15,#0x1
0b8576  calls 0x0dfa30
0b857a  mov r12,0xe76e
0b857e  mov r13,0xe770
0b8582  add r12,#0x115
0b8586  addc r13,#0x0
0b8588  mov r14,r0
0b858a  mov r15,#0x1
0b858c  calls 0x0dfa30
0b8590  add r0,#0x2
0b8592  rets
*/
