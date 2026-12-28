// FUN_0de52e @ 0de52e  (44 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0de52e(undefined2 param_1,undefined2 param_2)

{
  DAT_00c04a = 0x20;
  DAT_00c090 = param_1;
  DAT_00c092 = param_2;
  FUN_0df536(param_1,param_2);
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
