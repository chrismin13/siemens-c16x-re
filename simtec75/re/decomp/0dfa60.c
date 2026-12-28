// nvm_flash_erase @ 0dfa60  (34 bytes)

/* boot service [0x208] flash sector erase wrapper (keys 0xC199=0x28, addr R13:R12) */

void nvm_flash_erase(undefined2 param_1,undefined2 param_2)

{
  v_flash_svc_key = 0x28;
  v_flash_svc_args = param_1;
  DAT_00f3a4 = param_2;
  sys_call_far_r4r5();
  return;
}


/* ---- disassembly ----
0dfa60  mov 0xf3a2,r12
0dfa64  mov 0xf3a4,r13
0dfa68  movb RL1,#0x28
0dfa6c  movb 0xc199,RL1
0dfa70  extp 0x0, #0x2
0dfa74  mov r4,0x208
0dfa78  mov r5,0x20a
0dfa7c  calls 0x0bfff8
0dfa80  rets
*/
