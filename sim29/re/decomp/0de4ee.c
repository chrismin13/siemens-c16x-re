// nvm_flash_prog_call @ 0de4ee  (64 bytes)

/* invokes bootloader flash-program service at far [0x00020E:0x000210] via sys_call_far_r4r5
   (0df536) with 0xC04A=0x20 and args in 0xC090..0xC096 */

void nvm_flash_prog_call(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4
                        )

{
  ushort uVar1;
  
  DAT_00c090 = param_1;
  DAT_00c092 = param_2;
  DAT_00c094 = param_3;
  DAT_00c096 = param_4;
  DAT_00c04a = 0x20;
  sys_call_far_r4r5(param_1,param_2,param_3,param_4);
  uVar1 = DAT_00fd0a;
  if ((uVar1 & 1) == 0) {
    uVar1 = DAT_00fd90;
    DAT_00fd90 = uVar1 | 0x400;
  }
  return;
}


/* ---- disassembly ----
0de4ee  mov [-r0],r15
0de4f0  mov [-r0],r14
0de4f2  mov [-r0],r13
0de4f4  mov [-r0],r12
0de4f6  mov 0xc090,r12
0de4fa  mov 0xc092,r13
0de4fe  mov 0xc094,r14
0de502  mov 0xc096,r15
0de506  movb RL4,#0x20
0de50a  movb 0xc04a,RL4
0de50e  extp 0x0, #0x1
0de512  mov r4,0x20e
0de516  extp 0x0, #0x1
0de51a  mov r5,0x210
0de51e  calls 0x0df536
0de522  jb 0xfd0a.0x0,0x0de528
0de526  bset 0xfd90.0xa
0de528  LAB_0de528: add r0,#0x8
0de52c  rets
*/
