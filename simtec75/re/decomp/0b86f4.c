// nvm_c8b5_write @ 0b86f4  (60 bytes)

/* at every save: stores the spare byte 0xC8B5 and its complement at +0x112/+0x113. Nothing in the
   program changes or uses the value */

void nvm_c8b5_write(void)

{
  undefined1 auStack_2 [2];
  
  nvm_flash_write(v_nvm_blk_base + 0x112,v_nvm_blk_base_hi + (ushort)(0xfeed < v_nvm_blk_base),
                  0xc8b5,1);
  nvm_flash_write(v_nvm_blk_base + 0x113,v_nvm_blk_base_hi + (ushort)(0xfeec < v_nvm_blk_base),
                  auStack_2,1);
  return;
}


/* ---- disassembly ----
0b86f4  sub r0,#0x2
0b86f6  mov r12,0xe76e
0b86fa  mov r13,0xe770
0b86fe  add r12,#0x112
0b8702  addc r13,#0x0
0b8704  mov r14,#0xc8b5
0b8708  mov r15,#0x1
0b870a  calls 0x0dfa30
0b870e  movb RL1,0xc8b5
0b8712  cplb RL1
0b8714  movb [r0],RL1
0b8716  mov r12,0xe76e
0b871a  mov r13,0xe770
0b871e  add r12,#0x113
0b8722  addc r13,#0x0
0b8724  mov r14,r0
0b8726  mov r15,#0x1
0b8728  calls 0x0dfa30
0b872c  add r0,#0x2
0b872e  rets
*/
