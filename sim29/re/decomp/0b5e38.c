// imm_key_generate_save @ 0b5e38  (144 bytes)

/* Generate 8 random PATS key bytes via two 0b5ec8 calls and persist 0xD7D1..0xD7D8 to NVM */

void imm_key_generate_save(void)

{
  undefined1 auStack_c [8];
  
  imm_rand32();
  imm_rand32();
  nvm_eeprom_write_field(0xd7d1,auStack_c,8);
  return;
}


/* ---- disassembly ----
0b5e38  mov [-r0],r9
0b5e3a  mov [-r0],r8
0b5e3c  sub r0,#0x8
0b5e40  calls 0x0b5ec8
0b5e44  mov r8,r4
0b5e46  mov r9,r5
0b5e48  mov r4,r8
0b5e4a  movb [r0],RL4
0b5e4c  mov r4,r8
0b5e4e  mov r5,r9
0b5e50  movb RL4,RH4
0b5e52  movb RH4,RL5
0b5e54  shr r5,#0x8
0b5e56  movb [r0+#0x1],RL4
0b5e5a  mov r4,r8
0b5e5c  mov r5,r9
0b5e5e  mov r4,r5
0b5e60  mov r5,0xff1c
0b5e64  movb [r0+#0x2],RL4
0b5e68  mov r4,r8
0b5e6a  mov r5,r9
0b5e6c  mov r4,r5
0b5e6e  shr r4,#0x8
0b5e70  mov r5,0xff1c
0b5e74  movb [r0+#0x3],RL4
0b5e78  calls 0x0b5ec8
0b5e7c  mov r8,r4
0b5e7e  mov r9,r5
0b5e80  mov r4,r8
0b5e82  movb [r0+#0x4],RL4
0b5e86  mov r4,r8
0b5e88  mov r5,r9
0b5e8a  movb RL4,RH4
0b5e8c  movb RH4,RL5
0b5e8e  shr r5,#0x8
0b5e90  movb [r0+#0x5],RL4
0b5e94  mov r4,r8
0b5e96  mov r5,r9
0b5e98  mov r4,r5
0b5e9a  mov r5,0xff1c
0b5e9e  movb [r0+#0x6],RL4
0b5ea2  mov r4,r8
0b5ea4  mov r5,r9
0b5ea6  mov r4,r5
0b5ea8  shr r4,#0x8
0b5eaa  mov r5,0xff1c
0b5eae  movb [r0+#0x7],RL4
0b5eb2  mov r12,#0xd7d1
0b5eb6  mov r13,r0
0b5eb8  mov r14,#0x8
0b5eba  calls 0x09aad2
0b5ebe  add r0,#0x8
0b5ec2  mov r8,[r0+]
0b5ec4  mov r9,[r0+]
0b5ec6  rets
*/
