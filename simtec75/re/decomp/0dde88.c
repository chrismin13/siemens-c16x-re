// nvm_load_e114 @ 0dde88  (60 bytes)

/* loads from the learned-values block at ECU start (and as reset to defaults when the group bit is
   set): the two misfire words 0xE116/0xE114, +0x4BC/+0x4BE; 0 if 0xE776.10. The program itself only
   ever writes 0 to them and reads them nowhere else */

void nvm_load_e114(void)

{
  if ((v_nvm_reset_mask_a & 0x400) != 0) {
    misf_nvm_default();
    return;
  }
  DAT_00e116 = *(undefined2 *)(v_nvm_blk_base + 0x4bc);
  DAT_00e114 = *(undefined2 *)(v_nvm_blk_base + 0x4be);
  return;
}


/* ---- disassembly ----
0dde88  mov r12,0xe776
0dde8c  jb r12.0xa,0x0ddebe
0dde90  mov r13,0xe76e
0dde94  mov r14,0xe770
0dde98  add r13,#0x4bc
0dde9c  addc r14,#0x0
0dde9e  exts r14, #0x1
0ddea0  mov r13,[r13]
0ddea2  mov 0xe116,r13
0ddea6  mov r14,0xe76e
0ddeaa  mov r15,0xe770
0ddeae  add r14,#0x4be
0ddeb2  addc r15,#0x0
0ddeb4  exts r15, #0x1
0ddeb6  mov r14,[r14]
0ddeb8  mov 0xe114,r14
0ddebc  rets
0ddebe  LAB_0ddebe: calls 0x0c6a36
0ddec2  rets
*/
