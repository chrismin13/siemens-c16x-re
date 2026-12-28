// nvm_store_thst_flags @ 0df77e  (86 bytes)

/* write the two thermostat-fault 0x33 latch bits to adaptive +0x556 / +0x557 (0xAA if 0xFD80.15 /
   0xFD80.14 else 0x55) via nvm_flash_write (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_thst_flags(void)

{
  undefined1 auStack_2 [2];
  
  nvm_flash_write(v_nvm_blk_base + 0x556,v_nvm_blk_base_hi + (ushort)(0xfaa9 < v_nvm_blk_base),
                  auStack_2,1);
  nvm_flash_write(v_nvm_blk_base + 0x557,v_nvm_blk_base_hi + (ushort)(0xfaa8 < v_nvm_blk_base),
                  auStack_2,1);
  return;
}


/* ---- disassembly ----
0df77e  sub r0,#0x2
0df780  jnb 0xfd80.0xf,0x0df78c
0df784  movb RL1,#0xaa
0df788  movb [r0],RL1
0df78a  jmpr cc_UC,0x0df792
0df78c  LAB_0df78c: movb RL1,#0x55
0df790  movb [r0],RL1
0df792  LAB_0df792: mov r12,0xe76e
0df796  mov r13,0xe770
0df79a  add r12,#0x556
0df79e  addc r13,#0x0
0df7a0  mov r14,r0
0df7a2  mov r15,#0x1
0df7a4  calls 0x0dfa30
0df7a8  jnb 0xfd80.0xe,0x0df7b4
0df7ac  movb RL1,#0xaa
0df7b0  movb [r0],RL1
0df7b2  jmpr cc_UC,0x0df7ba
0df7b4  LAB_0df7b4: movb RL1,#0x55
0df7b8  movb [r0],RL1
0df7ba  LAB_0df7ba: mov r12,0xe76e
0df7be  mov r13,0xe770
0df7c2  add r12,#0x557
0df7c6  addc r13,#0x0
0df7c8  mov r14,r0
0df7ca  mov r15,#0x1
0df7cc  calls 0x0dfa30
0df7d0  add r0,#0x2
0df7d2  rets
*/
