// nvm_store_thr_stops @ 0dec8e  (142 bytes)

/* write the learned throttle stops 0xE48E/0xE490/0xE48A/0xE48C to adaptive +0x22A..+0x230 and the
   learned marker (+0x232 = 0xAA if 0xFD6A.4 else 0x55) via nvm_flash_write (0dfa30). From
   nvm_store_all (0df7d4) */

void nvm_store_thr_stops(void)

{
  undefined1 auStack_2 [2];
  
  nvm_flash_write(v_nvm_blk_base + 0x22a,v_nvm_blk_base_hi + (ushort)(0xfdd5 < v_nvm_blk_base),
                  0xe48e,2);
  nvm_flash_write(v_nvm_blk_base + 0x22c,v_nvm_blk_base_hi + (ushort)(0xfdd3 < v_nvm_blk_base),
                  0xe490,2);
  nvm_flash_write(v_nvm_blk_base + 0x22e,v_nvm_blk_base_hi + (ushort)(0xfdd1 < v_nvm_blk_base),
                  0xe48a,2);
  nvm_flash_write(v_nvm_blk_base + 0x230,v_nvm_blk_base_hi + (ushort)(0xfdcf < v_nvm_blk_base),
                  0xe48c,2);
  nvm_flash_write(v_nvm_blk_base + 0x232,v_nvm_blk_base_hi + (ushort)(0xfdcd < v_nvm_blk_base),
                  auStack_2,1);
  return;
}


/* ---- disassembly ----
0dec8e  sub r0,#0x2
0dec90  mov r12,0xe76e
0dec94  mov r13,0xe770
0dec98  add r12,#0x22a
0dec9c  addc r13,#0x0
0dec9e  mov r14,#0xe48e
0deca2  mov r15,#0x2
0deca4  calls 0x0dfa30
0deca8  mov r12,0xe76e
0decac  mov r13,0xe770
0decb0  add r12,#0x22c
0decb4  addc r13,#0x0
0decb6  mov r14,#0xe490
0decba  mov r15,#0x2
0decbc  calls 0x0dfa30
0decc0  mov r12,0xe76e
0decc4  mov r13,0xe770
0decc8  add r12,#0x22e
0deccc  addc r13,#0x0
0decce  mov r14,#0xe48a
0decd2  mov r15,#0x2
0decd4  calls 0x0dfa30
0decd8  mov r12,0xe76e
0decdc  mov r13,0xe770
0dece0  add r12,#0x230
0dece4  addc r13,#0x0
0dece6  mov r14,#0xe48c
0decea  mov r15,#0x2
0decec  calls 0x0dfa30
0decf0  jnb 0xfd6a.0x4,0x0decfc
0decf4  movb RL1,#0xaa
0decf8  movb [r0],RL1
0decfa  jmpr cc_UC,0x0ded02
0decfc  LAB_0decfc: movb RL1,#0x55
0ded00  movb [r0],RL1
0ded02  LAB_0ded02: mov r12,0xe76e
0ded06  mov r13,0xe770
0ded0a  add r12,#0x232
0ded0e  addc r13,#0x0
0ded10  mov r14,r0
0ded12  mov r15,#0x1
0ded14  calls 0x0dfa30
0ded18  add r0,#0x2
0ded1a  rets
*/
