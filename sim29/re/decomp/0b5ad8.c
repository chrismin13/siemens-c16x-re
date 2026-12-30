// imm_nvm_save_key_default @ 0b5ad8  (84 bytes)

/* Write default 8-byte PATS key block 0xD7D1..0xD7D8 to NVM via 0x09AAD2 */

void imm_nvm_save_key_default(void)

{
  undefined1 auStack_8 [8];
  
  nvm_eeprom_write_field(0xd7d1,auStack_8,8);
  return;
}


/* ---- disassembly ----
0b5ad8  sub r0,#0x8
0b5adc  movb RL4,#0xab
0b5ae0  movb [r0],RL4
0b5ae2  movb RL5,#0x23
0b5ae6  movb [r0+#0x1],RL5
0b5aea  movb RL3,#0xca
0b5aee  movb [r0+#0x2],RL3
0b5af2  movb RL2,#0x45
0b5af6  movb [r0+#0x3],RL2
0b5afa  movb RL1,#0x61
0b5afe  movb [r0+#0x4],RL1
0b5b02  movb RL4,#0x77
0b5b06  movb [r0+#0x5],RL4
0b5b0a  movb RL4,#0xfe
0b5b0e  movb [r0+#0x6],RL4
0b5b12  movb RL4,#0xac
0b5b16  movb [r0+#0x7],RL4
0b5b1a  mov r12,#0xd7d1
0b5b1e  mov r13,r0
0b5b20  mov r14,#0x8
0b5b22  calls 0x09aad2
0b5b26  add r0,#0x8
0b5b2a  rets
*/
