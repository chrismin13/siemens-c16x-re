// nvm_store_e3ce_grp @ 0df214  (50 bytes)

/* saves to the learned-values block (every power-down): learned tooth errors of the crank wheel and
   learning left (0xE3D0[4], 0xE3CE), +0x4B2/+0x4B4 */

void nvm_store_e3ce_grp(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x4b4,v_nvm_blk_base_hi + (ushort)(0xfb4b < v_nvm_blk_base),
                  0xe3d0,8);
  nvm_flash_write(v_nvm_blk_base + 0x4b2,v_nvm_blk_base_hi + (ushort)(0xfb4d < v_nvm_blk_base),
                  0xe3ce,2);
  return;
}


/* ---- disassembly ----
0df214  mov r12,0xe76e
0df218  mov r13,0xe770
0df21c  add r12,#0x4b4
0df220  addc r13,#0x0
0df222  mov r14,#0xe3d0
0df226  mov r15,#0x8
0df228  calls 0x0dfa30
0df22c  mov r12,0xe76e
0df230  mov r13,0xe770
0df234  add r12,#0x4b2
0df238  addc r13,#0x0
0df23a  mov r14,#0xe3ce
0df23e  mov r15,#0x2
0df240  calls 0x0dfa30
0df244  rets
*/
