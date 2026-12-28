// nvm_store_idle_floor @ 0df18c  (50 bytes)

/* write the NV idle floors 0xE774 and 0xE772 to adaptive +0x4AA / +0x4AC via nvm_flash_write
   (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_idle_floor(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x4aa,v_nvm_blk_base_hi + (ushort)(0xfb55 < v_nvm_blk_base),
                  (short)&DAT_07e774,2);
  nvm_flash_write(v_nvm_blk_base + 0x4ac,v_nvm_blk_base_hi + (ushort)(0xfb53 < v_nvm_blk_base),
                  0xe772,2);
  return;
}


/* ---- disassembly ----
0df18c  mov r12,0xe76e
0df190  mov r13,0xe770
0df194  add r12,#0x4aa
0df198  addc r13,#0x0
0df19a  mov r14,#0xe774
0df19e  mov r15,#0x2
0df1a0  calls 0x0dfa30
0df1a4  mov r12,0xe76e
0df1a8  mov r13,0xe770
0df1ac  add r12,#0x4ac
0df1b0  addc r13,#0x0
0df1b2  mov r14,#0xe772
0df1b6  mov r15,#0x2
0df1b8  calls 0x0dfa30
0df1bc  rets
*/
