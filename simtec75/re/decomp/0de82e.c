// nvm_store_imm_state @ 0de82e  (146 bytes)

/* write the immobiliser state to adaptive +0x8C..+0x97: 0xCC9F (+0x8D), attempts 0xCCA0 (+0x8E),
   0xCC80 (+0x8C), flags 0xCCF2 (+0x90, 2 bytes), LCG seeds 0xCCF8 (+0x92, 4 bytes) and 0xCCFC
   (+0x96, 4 bytes), via nvm_flash_write (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_imm_state(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x8d,v_nvm_blk_base_hi + (ushort)(0xff72 < v_nvm_blk_base),0xcc9f
                  ,1);
  nvm_flash_write(v_nvm_blk_base + 0x8e,v_nvm_blk_base_hi + (ushort)(0xff71 < v_nvm_blk_base),0xcca0
                  ,1);
  nvm_flash_write(v_nvm_blk_base + 0x8c,v_nvm_blk_base_hi + (ushort)(0xff73 < v_nvm_blk_base),0xcc80
                  ,1);
  nvm_flash_write(v_nvm_blk_base + 0x90,v_nvm_blk_base_hi + (ushort)(0xff6f < v_nvm_blk_base),0xccf2
                  ,2);
  nvm_flash_write(v_nvm_blk_base + 0x92,v_nvm_blk_base_hi + (ushort)(0xff6d < v_nvm_blk_base),0xccf8
                  ,4);
  nvm_flash_write(v_nvm_blk_base + 0x96,v_nvm_blk_base_hi + (ushort)(0xff69 < v_nvm_blk_base),0xccfc
                  ,4);
  return;
}


/* ---- disassembly ----
0de82e  mov r12,0xe76e
0de832  mov r13,0xe770
0de836  add r12,#0x8d
0de83a  addc r13,#0x0
0de83c  mov r14,#0xcc9f
0de840  mov r15,#0x1
0de842  calls 0x0dfa30
0de846  mov r12,0xe76e
0de84a  mov r13,0xe770
0de84e  add r12,#0x8e
0de852  addc r13,#0x0
0de854  mov r14,#0xcca0
0de858  mov r15,#0x1
0de85a  calls 0x0dfa30
0de85e  mov r12,0xe76e
0de862  mov r13,0xe770
0de866  add r12,#0x8c
0de86a  addc r13,#0x0
0de86c  mov r14,#0xcc80
0de870  mov r15,#0x1
0de872  calls 0x0dfa30
0de876  mov r12,0xe76e
0de87a  mov r13,0xe770
0de87e  add r12,#0x90
0de882  addc r13,#0x0
0de884  mov r14,#0xccf2
0de888  mov r15,#0x2
0de88a  calls 0x0dfa30
0de88e  mov r12,0xe76e
0de892  mov r13,0xe770
0de896  add r12,#0x92
0de89a  addc r13,#0x0
0de89c  mov r14,#0xccf8
0de8a0  mov r15,#0x4
0de8a2  calls 0x0dfa30
0de8a6  mov r12,0xe76e
0de8aa  mov r13,0xe770
0de8ae  add r12,#0x96
0de8b2  addc r13,#0x0
0de8b4  mov r14,#0xccfc
0de8b8  mov r15,#0x4
0de8ba  calls 0x0dfa30
0de8be  rets
*/
