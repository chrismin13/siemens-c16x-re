// imm_prng_step @ 0b5f32  (38 bytes)

/* Step 16-bit PATS PRNG state 0xD7CA using T1, 0xE799, and library PRNG 0x0DF4B4/0x0DF466 */

void imm_prng_step(void)

{
  undefined2 uVar1;
  byte bVar2;
  short sVar3;
  short sVar4;
  
  sVar3 = T1;
  sVar4 = v_imm_prng_state;
  v_imm_prng_state = sVar4 + sVar3;
  bVar2 = v_nvm_warm_restore_cnt;
  sVar4 = v_imm_prng_state;
  v_imm_prng_state = sVar4 + (ushort)bVar2;
  uVar1 = v_imm_prng_state;
  lib_srand(uVar1);
  sVar4 = lib_rand();
  v_imm_prng_state = sVar4 * 2 + 1;
  return;
}


/* ---- disassembly ----
0b5f32  mov r4,0xfe52
0b5f36  add 0xd7ca,r4
0b5f3a  movbz r4,0xe799
0b5f3e  add 0xd7ca,r4
0b5f42  mov r12,0xd7ca
0b5f46  calls 0x0df4b4
0b5f4a  calls 0x0df466
0b5f4e  shl r4,#0x1
0b5f50  add r4,#0x1
0b5f52  mov 0xd7ca,r4
0b5f56  rets
*/
