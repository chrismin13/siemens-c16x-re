// nvm_store_ccp_resume @ 0df292  (92 bytes)

/* write CCP/DAQ resume to adaptive +0x4C2..+0x4C4: 0xC1A4 (+0x4C2), 0xC1A5 (+0x4C3), then decrement
   0xCC41 if still running (not 0xFD3A.7 and not KL15 0xFD8A.11) and write it to +0x4C4, via
   nvm_flash_write (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_ccp_resume(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x4c2,v_nvm_blk_base_hi + (ushort)(0xfb3d < v_nvm_blk_base),
                  0xc1a4,1);
  nvm_flash_write(v_nvm_blk_base + 0x4c3,v_nvm_blk_base_hi + (ushort)(0xfb3c < v_nvm_blk_base),
                  0xc1a5,1);
  if ((((v_drv_misc_flags & 0x80) == 0) && ((v_pwr_flags & 0x800) == 0)) && (DAT_00cc41 != '\0')) {
    DAT_00cc41 = DAT_00cc41 + -1;
  }
  nvm_flash_write(v_nvm_blk_base + 0x4c4,v_nvm_blk_base_hi + (ushort)(0xfb3b < v_nvm_blk_base),
                  0xcc41,1);
  return;
}


/* ---- disassembly ----
0df292  mov r12,0xe76e
0df296  mov r13,0xe770
0df29a  add r12,#0x4c2
0df29e  addc r13,#0x0
0df2a0  mov r14,#0xc1a4
0df2a4  mov r15,#0x1
0df2a6  calls 0x0dfa30
0df2aa  mov r12,0xe76e
0df2ae  mov r13,0xe770
0df2b2  add r12,#0x4c3
0df2b6  addc r13,#0x0
0df2b8  mov r14,#0xc1a5
0df2bc  mov r15,#0x1
0df2be  calls 0x0dfa30
0df2c2  jb 0xfd3a.0x7,0x0df2d4
0df2c6  jb 0xfd8a.0xb,0x0df2d4
0df2ca  movb RL1,0xcc41
0df2ce  jmpr cc_EQ,0x0df2d4
0df2d0  addb 0xcc41,0xff1e
0df2d4  LAB_0df2d4: mov r12,0xe76e
0df2d8  mov r13,0xe770
0df2dc  add r12,#0x4c4
0df2e0  addc r13,#0x0
0df2e2  mov r14,#0xcc41
0df2e6  mov r15,#0x1
0df2e8  calls 0x0dfa30
0df2ec  rets
*/
