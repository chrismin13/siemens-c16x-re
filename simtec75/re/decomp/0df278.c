// nvm_store_cb44_temp @ 0df278  (26 bytes)

/* write the stored temperature byte 0xCB44 to adaptive +0x4C0 via nvm_flash_write (0dfa30). From
   nvm_store_all (0df7d4) */

void nvm_store_cb44_temp(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x4c0,v_nvm_blk_base_hi + (ushort)(0xfb3f < v_nvm_blk_base),
                  0xcb44,1);
  return;
}


/* ---- disassembly ----
0df278  mov r12,0xe76e
0df27c  mov r13,0xe770
0df280  add r12,#0x4c0
0df284  addc r13,#0x0
0df286  mov r14,#0xcb44
0df28a  mov r15,#0x1
0df28c  calls 0x0dfa30
0df290  rets
*/
