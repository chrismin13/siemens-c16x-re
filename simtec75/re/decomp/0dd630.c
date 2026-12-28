// nvm_load_cc44 @ 0dd630  (64 bytes)

/* restore 0xCC44 and 0xCB4A from adaptive +0x4B0 / +0x4B1 (0x0dd648) unless reset bit 0xE776.14;
   else 0xCC44 = 0 and cat_coldstart_cnt_clr (0ce8fa). 0xCC44 holds the four 2-bit fields packed
   from 0xFD88.0..3 (see nvm_store_cc44). From nvm_app_restore_all (0dcc36) */

void nvm_load_cc44(void)

{
  if ((v_nvm_reset_mask_a & 0x4000) != 0) {
    DAT_00cc44 = 0;
    cat_coldstart_cnt_clr();
    return;
  }
  DAT_00cc44 = *(undefined1 *)
                ((uint3)(v_nvm_blk_base + 0x4b0) +
                (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb4f < v_nvm_blk_base)) * 0x10000);
  v_cat_coldstart_cnt =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x4b1) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb4e < v_nvm_blk_base)) * 0x10000);
  return;
}


/* ---- disassembly ----
0dd630  mov r12,0xe776
0dd634  jb r12.0xe,0x0dd666
0dd638  mov r13,0xe76e
0dd63c  mov r14,0xe770
0dd640  add r13,#0x4b0
0dd644  addc r14,#0x0
0dd646  exts r14, #0x1
0dd648  movb RL1,[r13]
0dd64a  movb 0xcc44,RL1
0dd64e  mov r13,0xe76e
0dd652  mov r14,0xe770
0dd656  add r13,#0x4b1
0dd65a  addc r14,#0x0
0dd65c  exts r14, #0x1
0dd65e  movb RL2,[r13]
0dd660  movb 0xcb4a,RL2
0dd664  rets
0dd666  LAB_0dd666: movb 0xcc44,0xff1c
0dd66a  calls 0x0ce8fa
0dd66e  rets
*/
