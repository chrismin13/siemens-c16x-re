// nvm_tyre_write @ 0b866c  (60 bytes)

/* writes 0xC8B3 and its complement to adaptive block +0xD2 / +0xD3 via nvm_flash_write (0dfa30).
   From nvm_store_all (0df7d4) */

void nvm_tyre_write(void)

{
  undefined1 auStack_2 [2];
  
  nvm_flash_write(v_nvm_blk_base + 0xd2,v_nvm_blk_base_hi + (ushort)(0xff2d < v_nvm_blk_base),0xc8b3
                  ,1);
  nvm_flash_write(v_nvm_blk_base + 0xd3,v_nvm_blk_base_hi + (ushort)(0xff2c < v_nvm_blk_base),
                  auStack_2,1);
  return;
}


/* ---- disassembly ----
0b866c  sub r0,#0x2
0b866e  movb RL1,0xc8b3
0b8672  cplb RL1
0b8674  movb [r0],RL1
0b8676  mov r12,0xe76e
0b867a  mov r13,0xe770
0b867e  add r12,#0xd2
0b8682  addc r13,#0x0
0b8684  mov r14,#0xc8b3
0b8688  mov r15,#0x1
0b868a  calls 0x0dfa30
0b868e  mov r12,0xe76e
0b8692  mov r13,0xe770
0b8696  add r12,#0xd3
0b869a  addc r13,#0x0
0b869c  mov r14,r0
0b869e  mov r15,#0x1
0b86a0  calls 0x0dfa30
0b86a4  add r0,#0x2
0b86a6  rets
*/
