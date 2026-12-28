// nvm_store_e09c_grp @ 0dec28  (102 bytes)

/* saves to the learned-values block (every power-down): learned air pressure and throttle-area
   corrections, +0x20A..+0x210. The two corrections are saved as the average of the old saved value
   and the present one (air_adapt_nvm_prestore) */

void nvm_store_e09c_grp(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x20a,v_nvm_blk_base_hi + (ushort)(0xfdf5 < v_nvm_blk_base),
                  0xe09c,2);
  nvm_flash_write(v_nvm_blk_base + 0x20c,v_nvm_blk_base_hi + (ushort)(0xfdf3 < v_nvm_blk_base),
                  0xd74e,2);
  air_adapt_nvm_prestore();
  nvm_flash_write(v_nvm_blk_base + 0x210,v_nvm_blk_base_hi + (ushort)(0xfdef < v_nvm_blk_base),
                  0xd754,2);
  nvm_flash_write(v_nvm_blk_base + 0x20e,v_nvm_blk_base_hi + (ushort)(0xfdf1 < v_nvm_blk_base),
                  0xd752,2);
  return;
}


/* ---- disassembly ----
0dec28  mov r12,0xe76e
0dec2c  mov r13,0xe770
0dec30  add r12,#0x20a
0dec34  addc r13,#0x0
0dec36  mov r14,#0xe09c
0dec3a  mov r15,#0x2
0dec3c  calls 0x0dfa30
0dec40  mov r12,0xe76e
0dec44  mov r13,0xe770
0dec48  add r12,#0x20c
0dec4c  addc r13,#0x0
0dec4e  mov r14,#0xd74e
0dec52  mov r15,#0x2
0dec54  calls 0x0dfa30
0dec58  calls 0x0c49d4
0dec5c  mov r12,0xe76e
0dec60  mov r13,0xe770
0dec64  add r12,#0x210
0dec68  addc r13,#0x0
0dec6a  mov r14,#0xd754
0dec6e  mov r15,#0x2
0dec70  calls 0x0dfa30
0dec74  mov r12,0xe76e
0dec78  mov r13,0xe770
0dec7c  add r12,#0x20e
0dec80  addc r13,#0x0
0dec82  mov r14,#0xd752
0dec86  mov r15,#0x2
0dec88  calls 0x0dfa30
0dec8c  rets
*/
