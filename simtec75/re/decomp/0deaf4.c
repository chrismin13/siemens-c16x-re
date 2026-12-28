// nvm_store_lam_ltft @ 0deaf4  (218 bytes)

/* write the long-term fuel trims to adaptive +0x212..+0x221: 0xF47A (+0x212),
   0xF470/0xF472/0xF474/0xF476/0xF478 (+0x214..+0x21C), 0xF5CC (+0x220), 0xF4AA (+0x21E), 0xCAF8
   (+0x221), via nvm_flash_write (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_lam_ltft(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x212,v_nvm_blk_base_hi + (ushort)(0xfded < v_nvm_blk_base),
                  0xf47a,2);
  nvm_flash_write(v_nvm_blk_base + 0x214,v_nvm_blk_base_hi + (ushort)(0xfdeb < v_nvm_blk_base),
                  0xf470,2);
  nvm_flash_write(v_nvm_blk_base + 0x216,v_nvm_blk_base_hi + (ushort)(0xfde9 < v_nvm_blk_base),
                  0xf472,2);
  nvm_flash_write(v_nvm_blk_base + 0x218,v_nvm_blk_base_hi + (ushort)(64999 < v_nvm_blk_base),0xf474
                  ,2);
  nvm_flash_write(v_nvm_blk_base + 0x21a,v_nvm_blk_base_hi + (ushort)(0xfde5 < v_nvm_blk_base),
                  0xf476,2);
  nvm_flash_write(v_nvm_blk_base + 0x21c,v_nvm_blk_base_hi + (ushort)(0xfde3 < v_nvm_blk_base),
                  0xf478,2);
  nvm_flash_write(v_nvm_blk_base + 0x220,v_nvm_blk_base_hi + (ushort)(0xfddf < v_nvm_blk_base),
                  0xf5cc,1);
  nvm_flash_write(v_nvm_blk_base + 0x21e,v_nvm_blk_base_hi + (ushort)(0xfde1 < v_nvm_blk_base),
                  0xf4aa,2);
  nvm_flash_write(v_nvm_blk_base + 0x221,v_nvm_blk_base_hi + (ushort)(0xfdde < v_nvm_blk_base),
                  0xcaf8,1);
  return;
}


/* ---- disassembly ----
0deaf4  mov r12,0xe76e
0deaf8  mov r13,0xe770
0deafc  add r12,#0x212
0deb00  addc r13,#0x0
0deb02  mov r14,#0xf47a
0deb06  mov r15,#0x2
0deb08  calls 0x0dfa30
0deb0c  mov r12,0xe76e
0deb10  mov r13,0xe770
0deb14  add r12,#0x214
0deb18  addc r13,#0x0
0deb1a  mov r14,#0xf470
0deb1e  mov r15,#0x2
0deb20  calls 0x0dfa30
0deb24  mov r12,0xe76e
0deb28  mov r13,0xe770
0deb2c  add r12,#0x216
0deb30  addc r13,#0x0
0deb32  mov r14,#0xf472
0deb36  mov r15,#0x2
0deb38  calls 0x0dfa30
0deb3c  mov r12,0xe76e
0deb40  mov r13,0xe770
0deb44  add r12,#0x218
0deb48  addc r13,#0x0
0deb4a  mov r14,#0xf474
0deb4e  mov r15,#0x2
0deb50  calls 0x0dfa30
0deb54  mov r12,0xe76e
0deb58  mov r13,0xe770
0deb5c  add r12,#0x21a
0deb60  addc r13,#0x0
0deb62  mov r14,#0xf476
0deb66  mov r15,#0x2
0deb68  calls 0x0dfa30
0deb6c  mov r12,0xe76e
0deb70  mov r13,0xe770
0deb74  add r12,#0x21c
0deb78  addc r13,#0x0
0deb7a  mov r14,#0xf478
0deb7e  mov r15,#0x2
0deb80  calls 0x0dfa30
0deb84  mov r12,0xe76e
0deb88  mov r13,0xe770
0deb8c  add r12,#0x220
0deb90  addc r13,#0x0
0deb92  mov r14,#0xf5cc
0deb96  mov r15,#0x1
0deb98  calls 0x0dfa30
0deb9c  mov r12,0xe76e
0deba0  mov r13,0xe770
0deba4  add r12,#0x21e
0deba8  addc r13,#0x0
0debaa  mov r14,#0xf4aa
0debae  mov r15,#0x2
0debb0  calls 0x0dfa30
0debb4  mov r12,0xe76e
0debb8  mov r13,0xe770
0debbc  add r12,#0x221
0debc0  addc r13,#0x0
0debc2  mov r14,#0xcaf8
0debc6  mov r15,#0x1
0debc8  calls 0x0dfa30
0debcc  rets
*/
