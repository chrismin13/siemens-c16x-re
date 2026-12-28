// nvm_store_grp_e3d8 @ 0df2ee  (488 bytes)

/* saves to the learned-values block (every power-down): misfire statistics, overspeed record and
   O2-sensor/catalyst monitor counters, +0x4C6..+0x4ED (see nvm_load_grp_e3d8). 0xF58A/8B are saved
   only if their monitor ran in this drive (0xFD62.9), otherwise the older values 0xCAFD/CAFE are
   kept */

void nvm_store_grp_e3d8(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x4ce,v_nvm_blk_base_hi + (ushort)(0xfb31 < v_nvm_blk_base),
                  0xe3d8,8);
  nvm_flash_write(v_nvm_blk_base + 0x4d6,v_nvm_blk_base_hi + (ushort)(0xfb29 < v_nvm_blk_base),
                  0xe3e0,8);
  nvm_flash_write(v_nvm_blk_base + 0x4c6,v_nvm_blk_base_hi + (ushort)(0xfb39 < v_nvm_blk_base),
                  0xe10a,2);
  nvm_flash_write(v_nvm_blk_base + 0x4c8,v_nvm_blk_base_hi + (ushort)(0xfb37 < v_nvm_blk_base),
                  0xe10e,2);
  nvm_flash_write(v_nvm_blk_base + 0x4ca,v_nvm_blk_base_hi + (ushort)(0xfb35 < v_nvm_blk_base),
                  0xe10c,2);
  nvm_flash_write(v_nvm_blk_base + 0x4cc,v_nvm_blk_base_hi + (ushort)(0xfb33 < v_nvm_blk_base),
                  0xe110,2);
  nvm_flash_write(v_nvm_blk_base + 0x4e4,v_nvm_blk_base_hi + (ushort)(0xfb1b < v_nvm_blk_base),
                  0xf5a2,1);
  nvm_flash_write(v_nvm_blk_base + 0x4e5,v_nvm_blk_base_hi + (ushort)(0xfb1a < v_nvm_blk_base),
                  0xf5a3,1);
  nvm_flash_write(v_nvm_blk_base + 0x4de,v_nvm_blk_base_hi + (ushort)(0xfb21 < v_nvm_blk_base),
                  0xe1a0,2);
  nvm_flash_write(v_nvm_blk_base + 0x4e0,v_nvm_blk_base_hi + (ushort)(0xfb1f < v_nvm_blk_base),
                  0xcae5,1);
  nvm_flash_write(v_nvm_blk_base + 0x4e2,v_nvm_blk_base_hi + (ushort)(0xfb1d < v_nvm_blk_base),
                  0xe1a2,2);
  if ((v_mon_flags_1 & 0x200) == 0) {
    nvm_flash_write(v_nvm_blk_base + 0x4e6,v_nvm_blk_base_hi + (ushort)(0xfb19 < v_nvm_blk_base),
                    0xcafd,1);
    nvm_flash_write(v_nvm_blk_base + 0x4e7,v_nvm_blk_base_hi + (ushort)(0xfb18 < v_nvm_blk_base),
                    0xcafe,1);
  }
  else {
    nvm_flash_write(v_nvm_blk_base + 0x4e6,v_nvm_blk_base_hi + (ushort)(0xfb19 < v_nvm_blk_base),
                    0xf58a,1);
    nvm_flash_write(v_nvm_blk_base + 0x4e7,v_nvm_blk_base_hi + (ushort)(0xfb18 < v_nvm_blk_base),
                    0xf58b,1);
  }
  nvm_flash_write(v_nvm_blk_base + 0x4e8,v_nvm_blk_base_hi + (ushort)(0xfb17 < v_nvm_blk_base),
                  0xcaf9,1);
  nvm_flash_write(v_nvm_blk_base + 0x4e9,v_nvm_blk_base_hi + (ushort)(0xfb16 < v_nvm_blk_base),
                  0xcafa,1);
  nvm_flash_write(v_nvm_blk_base + 0x4ea,v_nvm_blk_base_hi + (ushort)(0xfb15 < v_nvm_blk_base),
                  0xcafb,1);
  nvm_flash_write(v_nvm_blk_base + 0x4eb,v_nvm_blk_base_hi + (ushort)(0xfb14 < v_nvm_blk_base),
                  0xcafc,1);
  nvm_flash_write(v_nvm_blk_base + 0x4ec,v_nvm_blk_base_hi + (ushort)(0xfb13 < v_nvm_blk_base),
                  0xcaf7,1);
  return;
}


/* ---- disassembly ----
0df2ee  mov r12,0xe76e
0df2f2  mov r13,0xe770
0df2f6  add r12,#0x4ce
0df2fa  addc r13,#0x0
0df2fc  mov r14,#0xe3d8
0df300  mov r15,#0x8
0df302  calls 0x0dfa30
0df306  mov r12,0xe76e
0df30a  mov r13,0xe770
0df30e  add r12,#0x4d6
0df312  addc r13,#0x0
0df314  mov r14,#0xe3e0
0df318  mov r15,#0x8
0df31a  calls 0x0dfa30
0df31e  mov r12,0xe76e
0df322  mov r13,0xe770
0df326  add r12,#0x4c6
0df32a  addc r13,#0x0
0df32c  mov r14,#0xe10a
0df330  mov r15,#0x2
0df332  calls 0x0dfa30
0df336  mov r12,0xe76e
0df33a  mov r13,0xe770
0df33e  add r12,#0x4c8
0df342  addc r13,#0x0
0df344  mov r14,#0xe10e
0df348  mov r15,#0x2
0df34a  calls 0x0dfa30
0df34e  mov r12,0xe76e
0df352  mov r13,0xe770
0df356  add r12,#0x4ca
0df35a  addc r13,#0x0
0df35c  mov r14,#0xe10c
0df360  mov r15,#0x2
0df362  calls 0x0dfa30
0df366  mov r12,0xe76e
0df36a  mov r13,0xe770
0df36e  add r12,#0x4cc
0df372  addc r13,#0x0
0df374  mov r14,#0xe110
0df378  mov r15,#0x2
0df37a  calls 0x0dfa30
0df37e  mov r12,0xe76e
0df382  mov r13,0xe770
0df386  add r12,#0x4e4
0df38a  addc r13,#0x0
0df38c  mov r14,#0xf5a2
0df390  mov r15,#0x1
0df392  calls 0x0dfa30
0df396  mov r12,0xe76e
0df39a  mov r13,0xe770
0df39e  add r12,#0x4e5
0df3a2  addc r13,#0x0
0df3a4  mov r14,#0xf5a3
0df3a8  mov r15,#0x1
0df3aa  calls 0x0dfa30
0df3ae  mov r12,0xe76e
0df3b2  mov r13,0xe770
0df3b6  add r12,#0x4de
0df3ba  addc r13,#0x0
0df3bc  mov r14,#0xe1a0
0df3c0  mov r15,#0x2
0df3c2  calls 0x0dfa30
0df3c6  mov r12,0xe76e
0df3ca  mov r13,0xe770
0df3ce  add r12,#0x4e0
0df3d2  addc r13,#0x0
0df3d4  mov r14,#0xcae5
0df3d8  mov r15,#0x1
0df3da  calls 0x0dfa30
0df3de  mov r12,0xe76e
0df3e2  mov r13,0xe770
0df3e6  add r12,#0x4e2
0df3ea  addc r13,#0x0
0df3ec  mov r14,#0xe1a2
0df3f0  mov r15,#0x2
0df3f2  calls 0x0dfa30
0df3f6  jnb 0xfd62.0x9,0x0df42c
0df3fa  mov r12,0xe76e
0df3fe  mov r13,0xe770
0df402  add r12,#0x4e6
0df406  addc r13,#0x0
0df408  mov r14,#0xf58a
0df40c  mov r15,#0x1
0df40e  calls 0x0dfa30
0df412  mov r12,0xe76e
0df416  mov r13,0xe770
0df41a  add r12,#0x4e7
0df41e  addc r13,#0x0
0df420  mov r14,#0xf58b
0df424  mov r15,#0x1
0df426  calls 0x0dfa30
0df42a  jmpr cc_UC,0x0df45c
0df42c  LAB_0df42c: mov r12,0xe76e
0df430  mov r13,0xe770
0df434  add r12,#0x4e6
0df438  addc r13,#0x0
0df43a  mov r14,#0xcafd
0df43e  mov r15,#0x1
0df440  calls 0x0dfa30
0df444  mov r12,0xe76e
0df448  mov r13,0xe770
0df44c  add r12,#0x4e7
0df450  addc r13,#0x0
0df452  mov r14,#0xcafe
0df456  mov r15,#0x1
0df458  calls 0x0dfa30
0df45c  LAB_0df45c: mov r12,0xe76e
0df460  mov r13,0xe770
0df464  add r12,#0x4e8
0df468  addc r13,#0x0
0df46a  mov r14,#0xcaf9
0df46e  mov r15,#0x1
0df470  calls 0x0dfa30
0df474  mov r12,0xe76e
0df478  mov r13,0xe770
0df47c  add r12,#0x4e9
0df480  addc r13,#0x0
0df482  mov r14,#0xcafa
0df486  mov r15,#0x1
0df488  calls 0x0dfa30
0df48c  mov r12,0xe76e
0df490  mov r13,0xe770
0df494  add r12,#0x4ea
0df498  addc r13,#0x0
0df49a  mov r14,#0xcafb
0df49e  mov r15,#0x1
0df4a0  calls 0x0dfa30
0df4a4  mov r12,0xe76e
0df4a8  mov r13,0xe770
0df4ac  add r12,#0x4eb
0df4b0  addc r13,#0x0
0df4b2  mov r14,#0xcafc
0df4b6  mov r15,#0x1
0df4b8  calls 0x0dfa30
0df4bc  mov r12,0xe76e
0df4c0  mov r13,0xe770
0df4c4  add r12,#0x4ec
0df4c8  addc r13,#0x0
0df4ca  mov r14,#0xcaf7
0df4ce  mov r15,#0x1
0df4d0  calls 0x0dfa30
0df4d4  rets
*/
