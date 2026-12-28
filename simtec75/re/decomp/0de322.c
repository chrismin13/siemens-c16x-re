// nvm_load_tq_mon_cnt @ 0de322  (38 bytes)

/* restore the torque-monitor pre-limit counter 0xE52E from adaptive +0x54E (0x0de33a) unless reset
   bit 0xE778.4 (then tq_mon_prelimit_cnt_clear 0d0ec4). From nvm_app_restore_all (0dcc36) and
   nvm_store_all (0df7d4) */

void nvm_load_tq_mon_cnt(void)

{
  if ((v_nvm_reset_mask_b & 0x10) != 0) {
    tq_mon_prelimit_cnt_clear();
    return;
  }
  DAT_00e52e = *(undefined2 *)(v_nvm_blk_base + 0x54e);
  return;
}


/* ---- disassembly ----
0de322  mov r12,0xe778
0de326  jb r12.0x4,0x0de342
0de32a  mov r13,0xe76e
0de32e  mov r14,0xe770
0de332  add r13,#0x54e
0de336  addc r14,#0x0
0de338  exts r14, #0x1
0de33a  mov r13,[r13]
0de33c  mov 0xe52e,r13
0de340  rets
0de342  LAB_0de342: calls 0x0d0ec4
0de346  rets
*/
