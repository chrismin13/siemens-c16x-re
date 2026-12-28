// nvm_store_e114 @ 0df246  (50 bytes)

/* saves to the learned-values block (every power-down): the misfire words 0xE116/0xE114 (always 0
   in this program), +0x4BC/+0x4BE */

void nvm_store_e114(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x4bc,v_nvm_blk_base_hi + (ushort)(0xfb43 < v_nvm_blk_base),
                  0xe116,2);
  nvm_flash_write(v_nvm_blk_base + 0x4be,v_nvm_blk_base_hi + (ushort)(0xfb41 < v_nvm_blk_base),
                  0xe114,2);
  return;
}


/* ---- disassembly ----
0df246  mov r12,0xe76e
0df24a  mov r13,0xe770
0df24e  add r12,#0x4bc
0df252  addc r13,#0x0
0df254  mov r14,#0xe116
0df258  mov r15,#0x2
0df25a  calls 0x0dfa30
0df25e  mov r12,0xe76e
0df262  mov r13,0xe770
0df266  add r12,#0x4be
0df26a  addc r13,#0x0
0df26c  mov r14,#0xe114
0df270  mov r15,#0x2
0df272  calls 0x0dfa30
0df276  rets
*/
