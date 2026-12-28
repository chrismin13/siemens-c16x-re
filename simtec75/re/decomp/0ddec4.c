// nvm_load_cb44_temp @ 0ddec4  (42 bytes)

/* restore the stored temperature byte 0xCB44 (ambient, DPID 11 b5) from adaptive +0x4C0 (0x0ddedc)
   unless reset bit 0xE776.11; default 0x5A (90). From nvm_app_restore_all (0dcc36) and
   nvm_store_all (0df7d4) */

void nvm_load_cb44_temp(void)

{
  if ((v_nvm_reset_mask_a & 0x800) != 0) {
    v_amb_temp = 0x5a;
    return;
  }
  v_amb_temp = *(undefined1 *)
                ((uint3)(v_nvm_blk_base + 0x4c0) +
                (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb3f < v_nvm_blk_base)) * 0x10000);
  return;
}


/* ---- disassembly ----
0ddec4  mov r12,0xe776
0ddec8  jb r12.0xb,0x0ddee4
0ddecc  mov r13,0xe76e
0dded0  mov r14,0xe770
0dded4  add r13,#0x4c0
0dded8  addc r14,#0x0
0ddeda  exts r14, #0x1
0ddedc  movb RL1,[r13]
0ddede  movb 0xcb44,RL1
0ddee2  rets
0ddee4  LAB_0ddee4: movb RL1,#0x5a
0ddee8  movb 0xcb44,RL1
0ddeec  rets
*/
