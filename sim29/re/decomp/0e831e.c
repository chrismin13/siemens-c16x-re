// nvm_lock_dec @ 0e831e  (16 bytes)

/* Boot-table entry 0x9020C: saturating-decrements power-down/NVM lock refcount v_nvm_lock_cnt
   (0xE3BE) */

void nvm_lock_dec(void)

{
  undefined1 uVar1;
  
  uVar1 = v_nvm_lock_cnt;
  uVar1 = lib_sub_sat_u8(uVar1,1);
  v_nvm_lock_cnt = uVar1;
  return;
}


/* ---- disassembly ----
0e831e  movbz r12,0xe3be
0e8322  mov r13,#0x1
0e8324  calls 0x099064
0e8328  movb 0xe3be,RL4
0e832c  rets
*/
