// imm_seed_step_save @ 0b5570  (30 bytes)

/* Step PATS PRNG (0b5f32) and persist seed byte 0xD7E2 to NVM */

void imm_seed_step_save(void)

{
  undefined2 uVar1;
  undefined1 auStack_2 [2];
  
  imm_prng_step();
  uVar1 = v_imm_prng_state;
  nvm_eeprom_write_field(0xd7e2,auStack_2,1);
  return;
}


/* ---- disassembly ----
0b5570  sub r0,#0x2
0b5572  calls 0x0b5f32
0b5576  mov r4,0xd7ca
0b557a  shr r4,#0x8
0b557c  movb [r0],RL4
0b557e  mov r12,#0xd7e2
0b5582  mov r13,r0
0b5584  mov r14,#0x1
0b5586  calls 0x09aad2
0b558a  add r0,#0x2
0b558c  rets
*/
