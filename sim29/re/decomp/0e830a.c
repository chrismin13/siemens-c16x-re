// nvm_lock_inc @ 0e830a  (20 bytes)

/* Boot-table entry 0x90208: saturating-increments power-down/NVM lock refcount v_nvm_lock_cnt
   (0xE3BE) unless 0xFD92.7 set */

void nvm_lock_inc(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar1 = DAT_00fd92;
  if ((uVar1 & 0x80) == 0) {
    uVar2 = v_nvm_lock_cnt;
    uVar2 = lib_add_sat_u8(uVar2,1);
    v_nvm_lock_cnt = uVar2;
  }
  return;
}


/* ---- disassembly ----
0e830a  jb 0xfd92.0x7,0x0e831c
0e830e  movbz r12,0xe3be
0e8312  mov r13,#0x1
0e8314  calls 0x09853e
0e8318  movb 0xe3be,RL4
0e831c  LAB_0e831c: rets
*/
