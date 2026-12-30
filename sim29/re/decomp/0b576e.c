// imm_nvm_factory_reset @ 0b576e  (230 bytes)

/* Reset PATS NVM block (0xD7D0..0xD7E1), clear 0xC2C6..CA, and initialize key block via 0b5ad8 or
   0b5e38 on 0xFD0A.9 */

void imm_nvm_factory_reset(void)

{
  undefined1 auStack_2 [2];
  
  nvm_eeprom_write_field(0xd7dc,auStack_2,1);
  imm_nvm_write_diag_vars();
  nvm_eeprom_write_field(0xd7da,auStack_2,1);
  DAT_00c2c6 = 0;
  DAT_00c2c8 = 0;
  DAT_00c2ca = 0;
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
  return;
}


/* ---- disassembly ----
0b576e  sub r0,#0x2
0b5770  extp 0x0, #0x1
0b5774  mov r4,0x212
0b5778  extp 0x0, #0x1
0b577c  mov r5,0x214
0b5780  add r4,#0x6
0b5782  addc r5,#0x0
0b5784  exts r5, #0x1
0b5786  movb RL3,[r4]
0b5788  movb [r0],RL3
0b578a  mov r12,#0xd7dc
0b578e  mov r13,r0
0b5790  mov r14,#0x1
0b5792  calls 0x09aad2
0b5796  calls 0x0b5476
0b579a  movb [r0],0x191a
0b579e  mov r12,#0xd7da
0b57a2  mov r13,r0
0b57a4  mov r14,#0x1
0b57a6  calls 0x09aad2
0b57aa  mov 0xc2c6,0xff1c
0b57ae  mov 0xc2c8,0xff1c
0b57b2  mov 0xc2ca,0xff1c
0b57b6  extp 0x0, #0x1
0b57ba  mov r4,0x212
0b57be  extp 0x0, #0x1
0b57c2  mov r5,0x214
0b57c6  add r4,#0x7
0b57c8  addc r5,#0x0
0b57ca  exts r5, #0x1
0b57cc  movb RL3,[r4]
0b57ce  cmpb RL3,#0xaa
0b57d2  jmpr cc_NE,0x0b57fa
0b57d4  movb RL4,#0x0
0b57d6  movb [r0],RL4
0b57d8  mov r12,#0xd7d0
0b57dc  mov r13,r0
0b57de  mov r14,#0x1
0b57e0  calls 0x09aad2
0b57e4  calls 0x0b5ad8
0b57e8  movb RL4,#0x1
0b57ea  movb [r0],RL4
0b57ec  mov r12,#0xd7db
0b57f0  mov r13,r0
0b57f2  mov r14,#0x1
0b57f4  calls 0x09aad2
0b57f8  jmpr cc_UC,0x0b581e
0b57fa  LAB_0b57fa: movb RL4,#0x1
0b57fc  movb [r0],RL4
0b57fe  mov r12,#0xd7d0
0b5802  mov r13,r0
0b5804  mov r14,#0x1
0b5806  calls 0x09aad2
0b580a  calls 0x0b5e38
0b580e  movb RL4,#0x0
0b5810  movb [r0],RL4
0b5812  mov r12,#0xd7db
0b5816  mov r13,r0
0b5818  mov r14,#0x1
0b581a  calls 0x09aad2
0b581e  LAB_0b581e: extp 0x0, #0x1
0b5822  mov r4,0x212
0b5826  extp 0x0, #0x1
0b582a  mov r5,0x214
0b582e  add r4,#0x5
0b5830  addc r5,#0x0
0b5832  exts r5, #0x1
0b5834  movb RL3,[r4]
0b5836  cmpb RL3,#0x0
0b5838  jmpr cc_NE,0x0b5840
0b583a  movb RL4,#0x0
0b583c  movb [r0],RL4
0b583e  jmpr cc_UC,0x0b5844
0b5840  LAB_0b5840: movb RL4,#0x1
0b5842  movb [r0],RL4
0b5844  LAB_0b5844: mov r12,#0xd7d9
0b5848  mov r13,r0
0b584a  mov r14,#0x1
0b584c  calls 0x09aad2
0b5850  add r0,#0x2
0b5852  rets
*/
