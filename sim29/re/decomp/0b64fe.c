// imm_nvm_first_init @ 0b64fe  (286 bytes)

/* First-boot NVM initialization (0xFD0A.8) of all PATS NVM fields 0xD7D0..0xD7E2 */

void imm_nvm_first_init(void)

{
  undefined2 uVar1;
  undefined1 auStack_2 [2];
  
  if (*(char *)((uint3)(DAT_000212 + 7) +
               (uint3)(DAT_000214 + (ushort)(0xfff8 < DAT_000212)) * 0x10000) == -0x56) {
    nvm_eeprom_write_field(0xd7d0,auStack_2,1);
    imm_nvm_save_key_default();
    nvm_eeprom_write_field(0xd7db,auStack_2,1);
  }
  else {
    nvm_eeprom_write_field(0xd7d0,auStack_2,1);
    imm_key_generate_save();
    nvm_eeprom_write_field(0xd7db,auStack_2,1);
  }
  nvm_eeprom_write_field(0xd7d9,auStack_2,1);
  nvm_eeprom_write_field(0xd7da,auStack_2,1);
  nvm_eeprom_write_field(0xd7dc,auStack_2,1);
  nvm_eeprom_write_field(0xd7dd,auStack_2,1);
  nvm_eeprom_write_field(0xd7de,auStack_2,1);
  nvm_eeprom_write_field(0xd7df,auStack_2,1);
  nvm_eeprom_write_field(0xd7e0,auStack_2,1);
  nvm_eeprom_write_field(0xd7e1,auStack_2,0);
  imm_prng_step();
  uVar1 = v_imm_prng_state;
  nvm_eeprom_write_field(0xd7e2,auStack_2,1);
  return;
}


/* ---- disassembly ----
0b64fe  sub r0,#0x2
0b6500  extp 0x0, #0x1
0b6504  mov r4,0x212
0b6508  extp 0x0, #0x1
0b650c  mov r5,0x214
0b6510  add r4,#0x7
0b6512  addc r5,#0x0
0b6514  exts r5, #0x1
0b6516  movb RL3,[r4]
0b6518  cmpb RL3,#0xaa
0b651c  jmpr cc_NE,0x0b6544
0b651e  movb RL4,#0x0
0b6520  movb [r0],RL4
0b6522  mov r12,#0xd7d0
0b6526  mov r13,r0
0b6528  mov r14,#0x1
0b652a  calls 0x09aad2
0b652e  calls 0x0b5ad8
0b6532  movb RL4,#0x1
0b6534  movb [r0],RL4
0b6536  mov r12,#0xd7db
0b653a  mov r13,r0
0b653c  mov r14,#0x1
0b653e  calls 0x09aad2
0b6542  jmpr cc_UC,0x0b6568
0b6544  LAB_0b6544: movb RL4,#0x1
0b6546  movb [r0],RL4
0b6548  mov r12,#0xd7d0
0b654c  mov r13,r0
0b654e  mov r14,#0x1
0b6550  calls 0x09aad2
0b6554  calls 0x0b5e38
0b6558  movb RL4,#0x0
0b655a  movb [r0],RL4
0b655c  mov r12,#0xd7db
0b6560  mov r13,r0
0b6562  mov r14,#0x1
0b6564  calls 0x09aad2
0b6568  LAB_0b6568: movb RL4,#0x1
0b656a  movb [r0],RL4
0b656c  mov r12,#0xd7d9
0b6570  mov r13,r0
0b6572  mov r14,#0x1
0b6574  calls 0x09aad2
0b6578  movb [r0],0x191a
0b657c  mov r12,#0xd7da
0b6580  mov r13,r0
0b6582  mov r14,#0x1
0b6584  calls 0x09aad2
0b6588  extp 0x0, #0x1
0b658c  mov r4,0x212
0b6590  extp 0x0, #0x1
0b6594  mov r5,0x214
0b6598  add r4,#0x6
0b659a  addc r5,#0x0
0b659c  exts r5, #0x1
0b659e  movb RL3,[r4]
0b65a0  movb [r0],RL3
0b65a2  mov r12,#0xd7dc
0b65a6  mov r13,r0
0b65a8  mov r14,#0x1
0b65aa  calls 0x09aad2
0b65ae  movb RL4,#0x33
0b65b2  movb [r0],RL4
0b65b4  mov r12,#0xd7dd
0b65b8  mov r13,r0
0b65ba  mov r14,#0x1
0b65bc  calls 0x09aad2
0b65c0  movb [r0],0x1968
0b65c4  mov r12,#0xd7de
0b65c8  mov r13,r0
0b65ca  mov r14,#0x1
0b65cc  calls 0x09aad2
0b65d0  movb RL4,#0x0
0b65d2  movb [r0],RL4
0b65d4  mov r12,#0xd7df
0b65d8  mov r13,r0
0b65da  mov r14,#0x1
0b65dc  calls 0x09aad2
0b65e0  movb RL4,#0x2
0b65e2  movb [r0],RL4
0b65e4  mov r12,#0xd7e0
0b65e8  mov r13,r0
0b65ea  mov r14,#0x1
0b65ec  calls 0x09aad2
0b65f0  movb RL4,#0x1
0b65f2  movb [r0],RL4
0b65f4  mov r12,#0xd7e1
0b65f8  mov r13,r0
0b65fa  mov r14,#0x0
0b65fc  calls 0x09aad2
0b6600  calls 0x0b5f32
0b6604  mov r4,0xd7ca
0b6608  shr r4,#0x8
0b660a  movb [r0],RL4
0b660c  mov r12,#0xd7e2
0b6610  mov r13,r0
0b6612  mov r14,#0x1
0b6614  calls 0x09aad2
0b6618  add r0,#0x2
0b661a  rets
*/
