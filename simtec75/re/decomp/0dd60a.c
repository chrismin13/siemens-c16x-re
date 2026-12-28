// nvm_load_clutch_learned @ 0dd60a  (38 bytes)

/* restore the learned-clutch marker bit 0xFDC4.1 (v_start_gear_flags) from adaptive +0x234 == 0xAA
   (0x0dd624), unless its reset bit 0xE776.4 is set. Also run from nvm_store_all to re-default it.
   Paired with nvm_store_clutch_learned (0dea64) */

void nvm_load_clutch_learned(void)

{
  v_start_gear_flags = v_start_gear_flags & 0xfffd;
  if (((v_nvm_reset_mask_a & 0x10) == 0) &&
     (*(char *)((uint3)(v_nvm_blk_base + 0x234) +
               (uint3)(v_nvm_blk_base_hi + (ushort)(0xfdcb < v_nvm_blk_base)) * 0x10000) == -0x56))
  {
    v_start_gear_flags = v_start_gear_flags | 2;
  }
  return;
}


/* ---- disassembly ----
0dd60a  bclr 0xfdc4.0x1
0dd60c  mov r12,0xe776
0dd610  jb r12.0x4,0x0dd62e
0dd614  mov r13,0xe76e
0dd618  mov r14,0xe770
0dd61c  add r13,#0x234
0dd620  addc r14,#0x0
0dd622  exts r14, #0x1
0dd624  movb RL1,[r13]
0dd626  cmpb RL1,#0xaa
0dd62a  jmpr cc_NE,0x0dd62e
0dd62c  bset 0xfdc4.0x1
0dd62e  LAB_0dd62e: rets
*/
