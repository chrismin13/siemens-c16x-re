// nvm_load_thr_stops @ 0dd8da  (168 bytes)

/* restore the learned throttle stops 0xE48E/0xE490/0xE48A/0xE48C from adaptive +0x22A..+0x230
   (0x0dd8f2); marker +0x232 != 0xAA clears 0xFD6A.4 (not learned). Reset bit 0xE776.7 -> cal
   defaults 0x703FC/0x703FD/0x70406/0x70407 each shifted left 2, and 0xFD6A.4 set. From
   nvm_app_restore_all (0dcc36) and nvm_store_all (0df7d4) */

void nvm_load_thr_stops(void)

{
  if ((v_nvm_reset_mask_a & 0x80) == 0) {
    v_thr_closed_tps1 = *(short *)(v_nvm_blk_base + 0x22a);
    v_thr_closed_tps2 = *(short *)(v_nvm_blk_base + 0x22c);
    v_thr_rest_tps1 = *(short *)(v_nvm_blk_base + 0x22e);
    v_thr_rest_tps2 = *(short *)(v_nvm_blk_base + 0x230);
    if (*(char *)((uint3)(v_nvm_blk_base + 0x232) +
                 (uint3)(v_nvm_blk_base_hi + (ushort)(0xfdcd < v_nvm_blk_base)) * 0x10000) != -0x56)
    {
      v_tps_start_flags = v_tps_start_flags & 0xffef;
      return;
    }
  }
  else {
    v_thr_closed_tps1 = (ushort)c_thr_stop_default_1 << 2;
    v_thr_closed_tps2 = (ushort)c_thr_stop_default_2 << 2;
    v_thr_rest_tps1 = (ushort)c_thr_stop_def_c << 2;
    v_thr_rest_tps2 = (ushort)c_thr_rest_def_tps2 << 2;
  }
  v_tps_start_flags = v_tps_start_flags | 0x10;
  return;
}


/* ---- disassembly ----
0dd8da  mov r12,0xe776
0dd8de  jb r12.0x7,0x0dd956
0dd8e2  mov r13,0xe76e
0dd8e6  mov r14,0xe770
0dd8ea  add r13,#0x22a
0dd8ee  addc r14,#0x0
0dd8f0  exts r14, #0x1
0dd8f2  mov r13,[r13]
0dd8f4  mov 0xe48e,r13
0dd8f8  mov r14,0xe76e
0dd8fc  mov r15,0xe770
0dd900  add r14,#0x22c
0dd904  addc r15,#0x0
0dd906  exts r15, #0x1
0dd908  mov r14,[r14]
0dd90a  mov 0xe490,r14
0dd90e  mov r15,0xe76e
0dd912  mov r1,0xe770
0dd916  add r15,#0x22e
0dd91a  addc r1,#0x0
0dd91c  exts r1, #0x1
0dd91e  mov r15,[r15]
0dd920  mov 0xe48a,r15
0dd924  mov r1,0xe76e
0dd928  mov r2,0xe770
0dd92c  add r1,#0x230
0dd930  addc r2,#0x0
0dd932  exts r2, #0x1
0dd934  mov r1,[r1]
0dd936  mov 0xe48c,r1
0dd93a  mov r2,0xe76e
0dd93e  mov r3,0xe770
0dd942  add r2,#0x232
0dd946  addc r3,#0x0
0dd948  exts r3, #0x1
0dd94a  movb RL2,[r2]
0dd94c  cmpb RL2,#0xaa
0dd950  jmpr cc_EQ,0x0dd97e
0dd952  bclr 0xfd6a.0x4
0dd954  rets
0dd956  LAB_0dd956: movbz r12,0x3fc
0dd95a  shl r12,#0x2
0dd95c  mov 0xe48e,r12
0dd960  movbz r13,0x3fd
0dd964  shl r13,#0x2
0dd966  mov 0xe490,r13
0dd96a  movbz r14,0x406
0dd96e  shl r14,#0x2
0dd970  mov 0xe48a,r14
0dd974  movbz r15,0x407
0dd978  shl r15,#0x2
0dd97a  mov 0xe48c,r15
0dd97e  LAB_0dd97e: bset 0xfd6a.0x4
0dd980  rets
*/
