// nvm_reprog_save @ 0e0514  (48 bytes)

/* boot entry table [6] (called by the boot loader on entry to programming): interrupts off, ADC
   off, nvm_blk_write with id from 0x9005C (NOT the normal 0x92DCE id) and key 0xAC53, 0xFD14.12 =
   !write error, sys_hw_resume */

void nvm_reprog_save(void)

{
  PSW = PSW & 0xf7ff;
  sys_call_far_r4r5();
  nvm_blk_write(0x5c,0x24,0xac53);
  DAT_00fd14 = DAT_00fd14 & 0xefff | ((v_nvm_flags & 0x80) >> 7 ^ 1) << 0xc;
  sys_call_far_r4r5();
  return;
}


/* ---- disassembly ----
0e0514  bclr 0xff10.0xb
0e0516  mov r4,0x8420
0e051a  mov r5,0x8422
0e051e  calls 0x0bfff8
0e0522  mov r12,#0x5c
0e0526  mov r13,#0x24
0e052a  mov r14,#0xac53
0e052e  calls 0x0e0022
0e0532  bmovn 0xfd14.0xc,0xfd84.0x7
0e0536  mov r4,0x842c
0e053a  mov r5,0x842e
0e053e  calls 0x0bfff8
0e0542  rets
*/
