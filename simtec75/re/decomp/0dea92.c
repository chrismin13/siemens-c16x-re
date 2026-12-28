// nvm_store_cc44 @ 0dea92  (98 bytes)

/* pack 0xFD88.0..3 into the four 2-bit fields of 0xCC44 (0x0dea96..0x0deabe), then write 0xCC44 to
   adaptive +0x4B0 and 0xCB4A to +0x4B1 via nvm_flash_write (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_cc44(void)

{
  DAT_00cc44 = 0;
  if ((DAT_00fd88 & 1) != 0) {
    DAT_00cc44 = 3;
  }
  if ((DAT_00fd88 & 2) != 0) {
    DAT_00cc44 = DAT_00cc44 | 0xc;
  }
  if ((DAT_00fd88 & 4) != 0) {
    DAT_00cc44 = DAT_00cc44 | 0x30;
  }
  if ((DAT_00fd88 & 8) != 0) {
    DAT_00cc44 = DAT_00cc44 | 0xc0;
  }
  nvm_flash_write(v_nvm_blk_base + 0x4b0,v_nvm_blk_base_hi + (ushort)(0xfb4f < v_nvm_blk_base),
                  0xcc44,1);
  nvm_flash_write(v_nvm_blk_base + 0x4b1,v_nvm_blk_base_hi + (ushort)(0xfb4e < v_nvm_blk_base),
                  0xcb4a,1);
  return;
}


/* ---- disassembly ----
0dea92  movb 0xcc44,0xff1c
0dea96  jnb 0xfd88.0x0,0x0deaa0
0dea9a  movb RL1,#0x3
0dea9c  movb 0xcc44,RL1
0deaa0  LAB_0deaa0: jnb 0xfd88.0x1,0x0deaaa
0deaa4  movb RL1,#0xc
0deaa6  orb 0xcc44,RL1
0deaaa  LAB_0deaaa: jnb 0xfd88.0x2,0x0deab6
0deaae  movb RL1,#0x30
0deab2  orb 0xcc44,RL1
0deab6  LAB_0deab6: jnb 0xfd88.0x3,0x0deac2
0deaba  movb RL1,#0xc0
0deabe  orb 0xcc44,RL1
0deac2  LAB_0deac2: mov r12,0xe76e
0deac6  mov r13,0xe770
0deaca  add r12,#0x4b0
0deace  addc r13,#0x0
0dead0  mov r14,#0xcc44
0dead4  mov r15,#0x1
0dead6  calls 0x0dfa30
0deada  mov r12,0xe76e
0deade  mov r13,0xe770
0deae2  add r12,#0x4b1
0deae6  addc r13,#0x0
0deae8  mov r14,#0xcb4a
0deaec  mov r15,#0x1
0deaee  calls 0x0dfa30
0deaf2  rets
*/
