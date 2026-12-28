// nvm_store_imm_cca3 @ 0de91c  (62 bytes)

/* write the immobiliser release byte 0xCCA3 to adaptive +0x9A..+0x9D as (v, v+1, v+2, ~v) via
   nvm_flash_write (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_imm_cca3(void)

{
  undefined1 auStack_4 [4];
  
  nvm_flash_write(v_nvm_blk_base + 0x9a,v_nvm_blk_base_hi + (ushort)(0xff65 < v_nvm_blk_base),
                  auStack_4,4);
  return;
}


/* ---- disassembly ----
0de91c  sub r0,#0x4
0de91e  movb [r0],0xcca3
0de922  movb RL1,0xcca3
0de926  addb RL1,#0x1
0de928  movb [r0+#0x1],RL1
0de92c  movb RL2,0xcca3
0de930  addb RL2,#0x2
0de932  movb [r0+#0x2],RL2
0de936  movb RL3,0xcca3
0de93a  cplb RL3
0de93c  movb [r0+#0x3],RL3
0de940  mov r12,0xe76e
0de944  mov r13,0xe770
0de948  add r12,#0x9a
0de94c  addc r13,#0x0
0de94e  mov r14,r0
0de950  mov r15,#0x4
0de952  calls 0x0dfa30
0de956  add r0,#0x4
0de958  rets
*/
