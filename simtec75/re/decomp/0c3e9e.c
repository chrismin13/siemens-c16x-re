// sens_oil_lvl_nvm_save @ 0c3e9e  (234 bytes)

/* save dynamic oil-level counters/timers to adaptive NVM +0x100..+0x110 on shutdown */

void sens_oil_lvl_nvm_save(void)

{
  if ((v_lam_oil_flags & 0x1000) != 0) {
    v_nvm_reset_mask_a = v_nvm_reset_mask_a | 0x2000;
    sens_oil_lvl_nvm_load();
  }
  nvm_flash_write(v_nvm_blk_base + 0x100,v_nvm_blk_base_hi + (ushort)(0xfeff < v_nvm_blk_base),
                  0xd6bc,2);
  nvm_flash_write(v_nvm_blk_base + 0x102,v_nvm_blk_base_hi + (ushort)(0xfefd < v_nvm_blk_base),
                  0xca79,1);
  nvm_flash_write(v_nvm_blk_base + 0x104,v_nvm_blk_base_hi + (ushort)(0xfefb < v_nvm_blk_base),
                  0xd6be,2);
  nvm_flash_write(v_nvm_blk_base + 0x106,v_nvm_blk_base_hi + (ushort)(0xfef9 < v_nvm_blk_base),
                  0xd6c0,2);
  nvm_flash_write(v_nvm_blk_base + 0x108,v_nvm_blk_base_hi + (ushort)(0xfef7 < v_nvm_blk_base),
                  0xca7a,1);
  nvm_flash_write(v_nvm_blk_base + 0x10a,v_nvm_blk_base_hi + (ushort)(0xfef5 < v_nvm_blk_base),
                  0xd6c2,2);
  nvm_flash_write(v_nvm_blk_base + 0x10c,v_nvm_blk_base_hi + (ushort)(0xfef3 < v_nvm_blk_base),
                  0xd6c4,2);
  nvm_flash_write(v_nvm_blk_base + 0x10e,v_nvm_blk_base_hi + (ushort)(0xfef1 < v_nvm_blk_base),
                  0xca7b,1);
  nvm_flash_write(v_nvm_blk_base + 0x110,v_nvm_blk_base_hi + (ushort)(0xfeef < v_nvm_blk_base),
                  0xd6c6,2);
  return;
}


/* ---- disassembly ----
0c3e9e  jnb 0xfd52.0xc,0x0c3eae
0c3ea2  mov r12,#0x2000
0c3ea6  or 0xe776,r12
0c3eaa  calls 0x0c3b70
0c3eae  LAB_0c3eae: mov r12,0xe76e
0c3eb2  mov r13,0xe770
0c3eb6  add r12,#0x100
0c3eba  addc r13,#0x0
0c3ebc  mov r14,#0xd6bc
0c3ec0  mov r15,#0x2
0c3ec2  calls 0x0dfa30
0c3ec6  mov r12,0xe76e
0c3eca  mov r13,0xe770
0c3ece  add r12,#0x102
0c3ed2  addc r13,#0x0
0c3ed4  mov r14,#0xca79
0c3ed8  mov r15,#0x1
0c3eda  calls 0x0dfa30
0c3ede  mov r12,0xe76e
0c3ee2  mov r13,0xe770
0c3ee6  add r12,#0x104
0c3eea  addc r13,#0x0
0c3eec  mov r14,#0xd6be
0c3ef0  mov r15,#0x2
0c3ef2  calls 0x0dfa30
0c3ef6  mov r12,0xe76e
0c3efa  mov r13,0xe770
0c3efe  add r12,#0x106
0c3f02  addc r13,#0x0
0c3f04  mov r14,#0xd6c0
0c3f08  mov r15,#0x2
0c3f0a  calls 0x0dfa30
0c3f0e  mov r12,0xe76e
0c3f12  mov r13,0xe770
0c3f16  add r12,#0x108
0c3f1a  addc r13,#0x0
0c3f1c  mov r14,#0xca7a
0c3f20  mov r15,#0x1
0c3f22  calls 0x0dfa30
0c3f26  mov r12,0xe76e
0c3f2a  mov r13,0xe770
0c3f2e  add r12,#0x10a
0c3f32  addc r13,#0x0
0c3f34  mov r14,#0xd6c2
0c3f38  mov r15,#0x2
0c3f3a  calls 0x0dfa30
0c3f3e  mov r12,0xe76e
0c3f42  mov r13,0xe770
0c3f46  add r12,#0x10c
0c3f4a  addc r13,#0x0
0c3f4c  mov r14,#0xd6c4
0c3f50  mov r15,#0x2
0c3f52  calls 0x0dfa30
0c3f56  mov r12,0xe76e
0c3f5a  mov r13,0xe770
0c3f5e  add r12,#0x10e
0c3f62  addc r13,#0x0
0c3f64  mov r14,#0xca7b
0c3f68  mov r15,#0x1
0c3f6a  calls 0x0dfa30
0c3f6e  mov r12,0xe76e
0c3f72  mov r13,0xe770
0c3f76  add r12,#0x110
0c3f7a  addc r13,#0x0
0c3f7c  mov r14,#0xd6c6
0c3f80  mov r15,#0x2
0c3f82  calls 0x0dfa30
0c3f86  rets
*/
