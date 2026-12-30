// nvm_flash_erase_call @ 0de52e  (44 bytes)

/* invokes bootloader flash-erase service at far [0x00020A:0x00020C] via sys_call_far_r4r5 (0df536)
   with 0xC04A=0x20 and args in 0xC090..0xC092 */

void nvm_flash_erase_call(undefined2 param_1,undefined2 param_2)

{
  DAT_00c04a = 0x20;
  DAT_00c090 = param_1;
  DAT_00c092 = param_2;
  sys_call_far_r4r5(param_1,param_2);
  return;
}


/* ---- disassembly ----
0de52e  mov [-r0],r13
0de530  mov [-r0],r12
0de532  movb RL4,#0x20
0de536  movb 0xc04a,RL4
0de53a  mov 0xc090,r12
0de53e  mov 0xc092,r13
0de542  extp 0x0, #0x1
0de546  mov r4,0x20a
0de54a  extp 0x0, #0x1
0de54e  mov r5,0x20c
0de552  calls 0x0df536
0de556  add r0,#0x4
0de558  rets
*/
