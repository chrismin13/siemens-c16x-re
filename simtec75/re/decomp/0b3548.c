// cru_store_learned @ 0b3548  (88 bytes)

/* CORRECTS cru_clear_learned in 06_0b2.tsv: writes [0xC7C1, 0xC7C1+1, 0xC7C1+2] to adaptive flash
   +0xCC..+0xCE via nvm_flash_write (0dfa30), called by nvm_store_all (0df7d4 at 0df954); never
   clears 0xC7C1 */

void cru_store_learned(void)

{
  undefined1 local_2 [2];
  
  nvm_flash_write(v_nvm_blk_base + 0xcc,v_nvm_blk_base_hi + (ushort)(0xff33 < v_nvm_blk_base),
                  local_2,1);
  nvm_flash_write(v_nvm_blk_base + 0xcd,v_nvm_blk_base_hi + (ushort)(0xff32 < v_nvm_blk_base),
                  local_2,1);
  nvm_flash_write(v_nvm_blk_base + 0xce,v_nvm_blk_base_hi + (ushort)(0xff31 < v_nvm_blk_base),
                  local_2,1);
  return;
}


/* ---- disassembly ----
0b3548  sub r0,#0x2
0b354a  movb [r0],0xc7c1
0b354e  mov r12,0xe76e
0b3552  mov r13,0xe770
0b3556  add r12,#0xcc
0b355a  addc r13,#0x0
0b355c  mov r14,r0
0b355e  mov r15,#0x1
0b3560  calls 0x0dfa30
0b3564  movb RL1,[r0]
0b3566  addb RL1,#0x1
0b3568  movb [r0],RL1
0b356a  mov r12,0xe76e
0b356e  mov r13,0xe770
0b3572  add r12,#0xcd
0b3576  addc r13,#0x0
0b3578  mov r14,r0
0b357a  mov r15,#0x1
0b357c  calls 0x0dfa30
0b3580  movb RL1,[r0]
0b3582  addb RL1,#0x1
0b3584  movb [r0],RL1
0b3586  mov r12,0xe76e
0b358a  mov r13,0xe770
0b358e  add r12,#0xce
0b3592  addc r13,#0x0
0b3594  mov r14,r0
0b3596  mov r15,#0x1
0b3598  calls 0x0dfa30
0b359c  add r0,#0x2
0b359e  rets
*/
