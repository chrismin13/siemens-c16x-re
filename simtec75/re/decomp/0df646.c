// nvm_store_d384_grp @ 0df646  (170 bytes)

/* write the idle-torque adaptation cells 0xD384/0xD388/0xD38A/0xD38C/0xD390/0xD386/0xD38E to
   adaptive +0x540..+0x54C via nvm_flash_write (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_d384_grp(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x540,v_nvm_blk_base_hi + (ushort)(0xfabf < v_nvm_blk_base),
                  0xd384,2);
  nvm_flash_write(v_nvm_blk_base + 0x542,v_nvm_blk_base_hi + (ushort)(0xfabd < v_nvm_blk_base),
                  0xd388,2);
  nvm_flash_write(v_nvm_blk_base + 0x544,v_nvm_blk_base_hi + (ushort)(0xfabb < v_nvm_blk_base),
                  0xd38a,2);
  nvm_flash_write(v_nvm_blk_base + 0x546,v_nvm_blk_base_hi + (ushort)(0xfab9 < v_nvm_blk_base),
                  0xd38c,2);
  nvm_flash_write(v_nvm_blk_base + 0x548,v_nvm_blk_base_hi + (ushort)(0xfab7 < v_nvm_blk_base),
                  0xd390,2);
  nvm_flash_write(v_nvm_blk_base + 0x54a,v_nvm_blk_base_hi + (ushort)(0xfab5 < v_nvm_blk_base),
                  0xd386,2);
  nvm_flash_write(v_nvm_blk_base + 0x54c,v_nvm_blk_base_hi + (ushort)(0xfab3 < v_nvm_blk_base),
                  0xd38e,2);
  return;
}


/* ---- disassembly ----
0df646  mov r12,0xe76e
0df64a  mov r13,0xe770
0df64e  add r12,#0x540
0df652  addc r13,#0x0
0df654  mov r14,#0xd384
0df658  mov r15,#0x2
0df65a  calls 0x0dfa30
0df65e  mov r12,0xe76e
0df662  mov r13,0xe770
0df666  add r12,#0x542
0df66a  addc r13,#0x0
0df66c  mov r14,#0xd388
0df670  mov r15,#0x2
0df672  calls 0x0dfa30
0df676  mov r12,0xe76e
0df67a  mov r13,0xe770
0df67e  add r12,#0x544
0df682  addc r13,#0x0
0df684  mov r14,#0xd38a
0df688  mov r15,#0x2
0df68a  calls 0x0dfa30
0df68e  mov r12,0xe76e
0df692  mov r13,0xe770
0df696  add r12,#0x546
0df69a  addc r13,#0x0
0df69c  mov r14,#0xd38c
0df6a0  mov r15,#0x2
0df6a2  calls 0x0dfa30
0df6a6  mov r12,0xe76e
0df6aa  mov r13,0xe770
0df6ae  add r12,#0x548
0df6b2  addc r13,#0x0
0df6b4  mov r14,#0xd390
0df6b8  mov r15,#0x2
0df6ba  calls 0x0dfa30
0df6be  mov r12,0xe76e
0df6c2  mov r13,0xe770
0df6c6  add r12,#0x54a
0df6ca  addc r13,#0x0
0df6cc  mov r14,#0xd386
0df6d0  mov r15,#0x2
0df6d2  calls 0x0dfa30
0df6d6  mov r12,0xe76e
0df6da  mov r13,0xe770
0df6de  add r12,#0x54c
0df6e2  addc r13,#0x0
0df6e4  mov r14,#0xd38e
0df6e8  mov r15,#0x2
0df6ea  calls 0x0dfa30
0df6ee  rets
*/
