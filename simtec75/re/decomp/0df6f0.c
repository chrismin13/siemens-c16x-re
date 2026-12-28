// nvm_store_start_adapt @ 0df6f0  (142 bytes)

/* write the marker (+0x554 = 0xAA if 0xFD6A.3 else 0x55) then start-enrichment adaptation
   0xC1DE/0xC1DF/0xC1E0 and saved fuel level 0xCB66 to adaptive +0x550..+0x553 via nvm_flash_write
   (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_start_adapt(void)

{
  undefined1 auStack_2 [2];
  
  nvm_flash_write(v_nvm_blk_base + 0x554,v_nvm_blk_base_hi + (ushort)(0xfaab < v_nvm_blk_base),
                  auStack_2,1);
  nvm_flash_write(v_nvm_blk_base + 0x550,v_nvm_blk_base_hi + (ushort)(0xfaaf < v_nvm_blk_base),
                  0xc1de,1);
  nvm_flash_write(v_nvm_blk_base + 0x551,v_nvm_blk_base_hi + (ushort)(0xfaae < v_nvm_blk_base),
                  0xc1df,1);
  nvm_flash_write(v_nvm_blk_base + 0x552,v_nvm_blk_base_hi + (ushort)(0xfaad < v_nvm_blk_base),
                  0xc1e0,1);
  nvm_flash_write(v_nvm_blk_base + 0x553,v_nvm_blk_base_hi + (ushort)(0xfaac < v_nvm_blk_base),
                  0xcb66,1);
  return;
}


/* ---- disassembly ----
0df6f0  sub r0,#0x2
0df6f2  jnb 0xfd6a.0x3,0x0df6fe
0df6f6  movb RL1,#0xaa
0df6fa  movb [r0],RL1
0df6fc  jmpr cc_UC,0x0df704
0df6fe  LAB_0df6fe: movb RL1,#0x55
0df702  movb [r0],RL1
0df704  LAB_0df704: mov r12,0xe76e
0df708  mov r13,0xe770
0df70c  add r12,#0x554
0df710  addc r13,#0x0
0df712  mov r14,r0
0df714  mov r15,#0x1
0df716  calls 0x0dfa30
0df71a  mov r12,0xe76e
0df71e  mov r13,0xe770
0df722  add r12,#0x550
0df726  addc r13,#0x0
0df728  mov r14,#0xc1de
0df72c  mov r15,#0x1
0df72e  calls 0x0dfa30
0df732  mov r12,0xe76e
0df736  mov r13,0xe770
0df73a  add r12,#0x551
0df73e  addc r13,#0x0
0df740  mov r14,#0xc1df
0df744  mov r15,#0x1
0df746  calls 0x0dfa30
0df74a  mov r12,0xe76e
0df74e  mov r13,0xe770
0df752  add r12,#0x552
0df756  addc r13,#0x0
0df758  mov r14,#0xc1e0
0df75c  mov r15,#0x1
0df75e  calls 0x0dfa30
0df762  mov r12,0xe76e
0df766  mov r13,0xe770
0df76a  add r12,#0x553
0df76e  addc r13,#0x0
0df770  mov r14,#0xcb66
0df774  mov r15,#0x1
0df776  calls 0x0dfa30
0df77a  add r0,#0x2
0df77c  rets
*/
