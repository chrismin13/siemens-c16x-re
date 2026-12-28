// nvm_flash_write @ 0dfa30  (48 bytes)

/* write R15 bytes from RAM R14 to 32-bit flash address R13:R12 via boot-block service at [0x0020C]
   (args 0xF3A2..0xF3A8, key 0xC199=0x28); success 0xFD14.12, else sets 0xFD84.7 (write error) */

void nvm_flash_write(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  v_flash_svc_key = 0x28;
  v_flash_svc_args = param_1;
  DAT_00f3a4 = param_2;
  DAT_00f3a6 = param_3;
  DAT_00f3a8 = param_4;
  sys_call_far_r4r5();
  if ((DAT_00fd14 & 0x1000) == 0) {
    v_nvm_flags = v_nvm_flags | 0x80;
  }
  return;
}


/* ---- disassembly ----
0dfa30  mov 0xf3a2,r12
0dfa34  mov 0xf3a4,r13
0dfa38  mov 0xf3a6,r14
0dfa3c  mov 0xf3a8,r15
0dfa40  movb RL1,#0x28
0dfa44  movb 0xc199,RL1
0dfa48  extp 0x0, #0x2
0dfa4c  mov r4,0x20c
0dfa50  mov r5,0x20e
0dfa54  calls 0x0bfff8
0dfa58  jb 0xfd14.0xc,0x0dfa5e
0dfa5c  bset 0xfd84.0x7
0dfa5e  LAB_0dfa5e: rets
*/
