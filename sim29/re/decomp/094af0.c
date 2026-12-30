// mon_freeze_nvram_clear @ 094af0  (72 bytes)

/* clears 5 complement-checked NVRAM heavy-fault freeze bytes 0xE7B4-0xE7B8 (~0xE7B9-0xE7BD) via
   09aac4; called by 0ddee4 */

void mon_freeze_nvram_clear(void)

{
  sys_pair8_write(0xe7b4,0xe7b9,0);
  sys_pair8_write(0xe7b5,0xe7ba,0);
  sys_pair8_write(0xe7b6,0xe7bb,0);
  sys_pair8_write(0xe7b7,0xe7bc,0);
  sys_pair8_write(0xe7b8,0xe7bd,0);
  return;
}


/* ---- disassembly ----
094af0  mov r12,#0xe7b4
094af4  mov r13,#0xe7b9
094af8  mov r14,#0x0
094afa  calls 0x09aac4
094afe  mov r12,#0xe7b5
094b02  mov r13,#0xe7ba
094b06  mov r14,#0x0
094b08  calls 0x09aac4
094b0c  mov r12,#0xe7b6
094b10  mov r13,#0xe7bb
094b14  mov r14,#0x0
094b16  calls 0x09aac4
094b1a  mov r12,#0xe7b7
094b1e  mov r13,#0xe7bc
094b22  mov r14,#0x0
094b24  calls 0x09aac4
094b28  mov r12,#0xe7b8
094b2c  mov r13,#0xe7bd
094b30  mov r14,#0x0
094b32  calls 0x09aac4
094b36  rets
*/
