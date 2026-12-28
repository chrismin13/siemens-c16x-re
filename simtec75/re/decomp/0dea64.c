// nvm_store_clutch_learned @ 0dea64  (46 bytes)

/* write the learned-clutch marker to adaptive +0x234: 0xAA when 0xFDC4.1 set else 0x55 (0x0dea66),
   via nvm_flash_write (0dfa30). From nvm_store_all (0df7d4). Paired with nvm_load_clutch_learned
   (0dd60a) */

void nvm_store_clutch_learned(void)

{
  undefined1 auStack_2 [2];
  
  nvm_flash_write(v_nvm_blk_base + 0x234,v_nvm_blk_base_hi + (ushort)(0xfdcb < v_nvm_blk_base),
                  auStack_2,2);
  return;
}


/* ---- disassembly ----
0dea64  sub r0,#0x2
0dea66  jnb 0xfdc4.0x1,0x0dea72
0dea6a  mov r12,#0xaa
0dea6e  mov [r0],r12
0dea70  jmpr cc_UC,0x0dea78
0dea72  LAB_0dea72: mov r12,#0x55
0dea76  mov [r0],r12
0dea78  LAB_0dea78: mov r12,0xe76e
0dea7c  mov r13,0xe770
0dea80  add r12,#0x234
0dea84  addc r13,#0x0
0dea86  mov r14,r0
0dea88  mov r15,#0x2
0dea8a  calls 0x0dfa30
0dea8e  add r0,#0x2
0dea90  rets
*/
