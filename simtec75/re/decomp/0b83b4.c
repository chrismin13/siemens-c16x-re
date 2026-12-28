// nvm_prog_counter_write @ 0b83b4  (106 bytes)

/* at every save: stores the counter 0xC8A1. When it has reached 0 on an ECU not yet secured, writes
   boot byte 0x3D00 = 0, which secures the ECU for good (Car Pass and security access needed from
   then on) */

void nvm_prog_counter_write(void)

{
  undefined1 auStack_2 [2];
  
  if (DAT_003d00 == -1) {
    if (v_prog_counter == '\0') {
      nvm_flash_write(0x3d00,0,auStack_2,1);
    }
  }
  else {
    v_prog_counter = '\0';
  }
  nvm_flash_write(v_nvm_blk_base + 0xd0,v_nvm_blk_base_hi + (ushort)(0xff2f < v_nvm_blk_base),0xc8a1
                  ,1);
  nvm_flash_write(v_nvm_blk_base + 0xd1,v_nvm_blk_base_hi + (ushort)(0xff2e < v_nvm_blk_base),
                  auStack_2,1);
  return;
}


/* ---- disassembly ----
0b83b4  sub r0,#0x2
0b83b6  extp 0x0, #0x1
0b83ba  movb RL1,0x3d00
0b83be  cmpb RL1,#0xff
0b83c2  jmpr cc_NE,0x0b83e0
0b83c4  movb RL2,0xc8a1
0b83c8  jmpr cc_NE,0x0b83e4
0b83ca  movb RL3,#0x0
0b83cc  movb [r0],RL3
0b83ce  mov r12,#0x3d00
0b83d2  mov r13,#0x0
0b83d6  mov r14,r0
0b83d8  mov r15,#0x1
0b83da  calls 0x0dfa30
0b83de  jmpr cc_UC,0x0b83e4
0b83e0  LAB_0b83e0: movb 0xc8a1,0xff1c
0b83e4  LAB_0b83e4: mov r12,0xe76e
0b83e8  mov r13,0xe770
0b83ec  add r12,#0xd0
0b83f0  addc r13,#0x0
0b83f2  mov r14,#0xc8a1
0b83f6  mov r15,#0x1
0b83f8  calls 0x0dfa30
0b83fc  movb RL1,0xc8a1
0b8400  cplb RL1
0b8402  movb [r0],RL1
0b8404  mov r12,0xe76e
0b8408  mov r13,0xe770
0b840c  add r12,#0xd1
0b8410  addc r13,#0x0
0b8412  mov r14,r0
0b8414  mov r15,#0x1
0b8416  calls 0x0dfa30
0b841a  add r0,#0x2
0b841c  rets
*/
