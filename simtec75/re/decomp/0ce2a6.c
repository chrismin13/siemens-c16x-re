// sys_egas_reset_latch_chk @ 0ce2a6  (48 bytes)

/* called by nvm_app_restore_all: checks complement pair 0xE7EC/0xE7EE == 0xAF50 to preserve
   E-gas/L2 limp latch (0xFD66.4) across warm resets */

void sys_egas_reset_latch_chk(void)

{
  if ((v_egas_reset_latch == -0x50b0) && (sys_pair16_check(0xe7ec,0xe7ee), (PSW & 0x40) == 0)) {
    v_ped_start_cat_flags = v_ped_start_cat_flags | 0x10;
  }
  else {
    v_ped_start_cat_flags = v_ped_start_cat_flags & 0xffef;
  }
  sys_pair16_write(0xe7ec,0xe7ee,0);
  return;
}


/* ---- disassembly ----
0ce2a6  mov r12,0xe7ec
0ce2aa  cmp r12,#0xaf50
0ce2ae  jmpr cc_NE,0x0ce2c4
0ce2b0  mov r12,#0xe7ec
0ce2b4  mov r13,#0xe7ee
0ce2b8  calls 0x099a56
0ce2bc  jb 0xff10.0x6,0x0ce2c4
0ce2c0  bset 0xfd66.0x4
0ce2c2  jmpr cc_UC,0x0ce2c6
0ce2c4  LAB_0ce2c4: bclr 0xfd66.0x4
0ce2c6  LAB_0ce2c6: mov r12,#0xe7ec
0ce2ca  mov r13,#0xe7ee
0ce2ce  mov r14,#0x0
0ce2d0  calls 0x099a4c
0ce2d4  rets
*/
