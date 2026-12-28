// sys_ols_nvm_store @ 0cc158  (438 bytes)

/* called by nvm_store_all: writes Oil Life System state to adaptive flash block +0xD4..+0xFF */

void sys_ols_nvm_store(void)

{
  undefined1 auStack_2 [2];
  
  nvm_flash_write(v_nvm_blk_base + 0xd4,v_nvm_blk_base_hi + (ushort)(0xff2b < v_nvm_blk_base),0xe42c
                  ,2);
  nvm_flash_write(v_nvm_blk_base + 0xd6,v_nvm_blk_base_hi + (ushort)(0xff29 < v_nvm_blk_base),0xe42e
                  ,2);
  nvm_flash_write(v_nvm_blk_base + 0xda,v_nvm_blk_base_hi + (ushort)(0xff25 < v_nvm_blk_base),0xe698
                  ,4);
  nvm_flash_write(v_nvm_blk_base + 0xde,v_nvm_blk_base_hi + (ushort)(0xff21 < v_nvm_blk_base),0xe69c
                  ,4);
  nvm_flash_write(v_nvm_blk_base + 0xe2,v_nvm_blk_base_hi + (ushort)(0xff1d < v_nvm_blk_base),0xe41a
                  ,2);
  nvm_flash_write(v_nvm_blk_base + 0xe5,v_nvm_blk_base_hi + (ushort)(0xff1a < v_nvm_blk_base),0xcb1b
                  ,6);
  nvm_flash_write(v_nvm_blk_base + 0xe4,v_nvm_blk_base_hi + (ushort)(0xff1b < v_nvm_blk_base),0xc901
                  ,1);
  nvm_flash_write(v_nvm_blk_base + 0xec,v_nvm_blk_base_hi + (ushort)(0xff13 < v_nvm_blk_base),0xe41c
                  ,2);
  nvm_flash_write(v_nvm_blk_base + 0xee,v_nvm_blk_base_hi + (ushort)(0xff11 < v_nvm_blk_base),0xe420
                  ,2);
  nvm_flash_write(v_nvm_blk_base + 0xf0,v_nvm_blk_base_hi + (ushort)(0xff0f < v_nvm_blk_base),0xe426
                  ,2);
  nvm_flash_write(v_nvm_blk_base + 0xf2,v_nvm_blk_base_hi + (ushort)(0xff0d < v_nvm_blk_base),0xcb22
                  ,8);
  nvm_flash_write(v_nvm_blk_base + 0xfa,v_nvm_blk_base_hi + (ushort)(0xff05 < v_nvm_blk_base),0xcb30
                  ,1);
  nvm_flash_write(v_nvm_blk_base + 0xfe,v_nvm_blk_base_hi + (ushort)(0xff01 < v_nvm_blk_base),0xe434
                  ,2);
  nvm_flash_write(v_nvm_blk_base + 0xd8,v_nvm_blk_base_hi + (ushort)(0xff27 < v_nvm_blk_base),
                  auStack_2,1);
  nvm_flash_write(v_nvm_blk_base + 0xfb,v_nvm_blk_base_hi + (ushort)(0xff04 < v_nvm_blk_base),
                  auStack_2,1);
  nvm_flash_write(v_nvm_blk_base + 0xfc,v_nvm_blk_base_hi + (ushort)(0xff03 < v_nvm_blk_base),
                  auStack_2,1);
  return;
}


/* ---- disassembly ----
0cc158  sub r0,#0x2
0cc15a  mov r12,0xe76e
0cc15e  mov r13,0xe770
0cc162  add r12,#0xd4
0cc166  addc r13,#0x0
0cc168  mov r14,#0xe42c
0cc16c  mov r15,#0x2
0cc16e  calls 0x0dfa30
0cc172  mov r12,0xe76e
0cc176  mov r13,0xe770
0cc17a  add r12,#0xd6
0cc17e  addc r13,#0x0
0cc180  mov r14,#0xe42e
0cc184  mov r15,#0x2
0cc186  calls 0x0dfa30
0cc18a  mov r12,0xe76e
0cc18e  mov r13,0xe770
0cc192  add r12,#0xda
0cc196  addc r13,#0x0
0cc198  mov r14,#0xe698
0cc19c  mov r15,#0x4
0cc19e  calls 0x0dfa30
0cc1a2  mov r12,0xe76e
0cc1a6  mov r13,0xe770
0cc1aa  add r12,#0xde
0cc1ae  addc r13,#0x0
0cc1b0  mov r14,#0xe69c
0cc1b4  mov r15,#0x4
0cc1b6  calls 0x0dfa30
0cc1ba  mov r12,0xe76e
0cc1be  mov r13,0xe770
0cc1c2  add r12,#0xe2
0cc1c6  addc r13,#0x0
0cc1c8  mov r14,#0xe41a
0cc1cc  mov r15,#0x2
0cc1ce  calls 0x0dfa30
0cc1d2  mov r12,0xe76e
0cc1d6  mov r13,0xe770
0cc1da  add r12,#0xe5
0cc1de  addc r13,#0x0
0cc1e0  mov r14,#0xcb1b
0cc1e4  mov r15,#0x6
0cc1e6  calls 0x0dfa30
0cc1ea  mov r12,0xe76e
0cc1ee  mov r13,0xe770
0cc1f2  add r12,#0xe4
0cc1f6  addc r13,#0x0
0cc1f8  mov r14,#0xc901
0cc1fc  mov r15,#0x1
0cc1fe  calls 0x0dfa30
0cc202  mov r12,0xe76e
0cc206  mov r13,0xe770
0cc20a  add r12,#0xec
0cc20e  addc r13,#0x0
0cc210  mov r14,#0xe41c
0cc214  mov r15,#0x2
0cc216  calls 0x0dfa30
0cc21a  mov r12,0xe76e
0cc21e  mov r13,0xe770
0cc222  add r12,#0xee
0cc226  addc r13,#0x0
0cc228  mov r14,#0xe420
0cc22c  mov r15,#0x2
0cc22e  calls 0x0dfa30
0cc232  mov r12,0xe76e
0cc236  mov r13,0xe770
0cc23a  add r12,#0xf0
0cc23e  addc r13,#0x0
0cc240  mov r14,#0xe426
0cc244  mov r15,#0x2
0cc246  calls 0x0dfa30
0cc24a  mov r12,0xe76e
0cc24e  mov r13,0xe770
0cc252  add r12,#0xf2
0cc256  addc r13,#0x0
0cc258  mov r14,#0xcb22
0cc25c  mov r15,#0x8
0cc25e  calls 0x0dfa30
0cc262  mov r12,0xe76e
0cc266  mov r13,0xe770
0cc26a  add r12,#0xfa
0cc26e  addc r13,#0x0
0cc270  mov r14,#0xcb30
0cc274  mov r15,#0x1
0cc276  calls 0x0dfa30
0cc27a  mov r12,0xe76e
0cc27e  mov r13,0xe770
0cc282  add r12,#0xfe
0cc286  addc r13,#0x0
0cc288  mov r14,#0xe434
0cc28c  mov r15,#0x2
0cc28e  calls 0x0dfa30
0cc292  jnb 0xfd64.0x7,0x0cc29e
0cc296  movb RL1,#0xaa
0cc29a  movb [r0],RL1
0cc29c  jmpr cc_UC,0x0cc2a4
0cc29e  LAB_0cc29e: movb RL1,#0x55
0cc2a2  movb [r0],RL1
0cc2a4  LAB_0cc2a4: mov r12,0xe76e
0cc2a8  mov r13,0xe770
0cc2ac  add r12,#0xd8
0cc2b0  addc r13,#0x0
0cc2b2  mov r14,r0
0cc2b4  mov r15,#0x1
0cc2b6  calls 0x0dfa30
0cc2ba  jnb 0xfd64.0x8,0x0cc2c6
0cc2be  movb RL1,#0xaa
0cc2c2  movb [r0],RL1
0cc2c4  jmpr cc_UC,0x0cc2cc
0cc2c6  LAB_0cc2c6: movb RL1,#0x55
0cc2ca  movb [r0],RL1
0cc2cc  LAB_0cc2cc: mov r12,0xe76e
0cc2d0  mov r13,0xe770
0cc2d4  add r12,#0xfb
0cc2d8  addc r13,#0x0
0cc2da  mov r14,r0
0cc2dc  mov r15,#0x1
0cc2de  calls 0x0dfa30
0cc2e2  jnb 0xfd4a.0x6,0x0cc2ee
0cc2e6  movb RL1,#0xaa
0cc2ea  movb [r0],RL1
0cc2ec  jmpr cc_UC,0x0cc2f4
0cc2ee  LAB_0cc2ee: movb RL1,#0x55
0cc2f2  movb [r0],RL1
0cc2f4  LAB_0cc2f4: mov r12,0xe76e
0cc2f8  mov r13,0xe770
0cc2fc  add r12,#0xfc
0cc300  addc r13,#0x0
0cc302  mov r14,r0
0cc304  mov r15,#0x1
0cc306  calls 0x0dfa30
0cc30a  add r0,#0x2
0cc30c  rets
*/
