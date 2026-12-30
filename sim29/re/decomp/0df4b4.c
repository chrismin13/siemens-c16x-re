// lib_srand @ 0df4b4  (14 bytes)

/* seeds PRNG v_rand_seed (0xF71C = R12, 0xF71E = 0) */

void lib_srand(undefined2 param_1)

{
  v_rand_seed = param_1;
  DAT_00f71e = 0;
  return;
}


/* ---- disassembly ----
0df4b4  mov r4,r12
0df4b6  mov r5,#0x0
0df4b8  mov 0xf71c,r4
0df4bc  mov 0xf71e,r5
0df4c0  rets
*/
