// sys_powerdown_kl15_on @ 0d12b4  (32 bytes)

/* KL15 on init (0ddb62): cancels power-down timer 0xF808=0, settle 0xF6D8=0, clears 0xFD66.3,
   releases after-run busy lock 0xF3F8 from v_nvm_lock_cnt (0xE3BE) */

void sys_powerdown_kl15_on(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  v_tmr_100ms_1_pwrdn = 0;
  v_pwrdn_settle_tmr = 0;
  uVar1 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar1 & 0xfff7;
  uVar2 = v_nvm_lock_cnt;
  uVar2 = lib_sub_sat_u8(uVar2,DAT_00f3f8);
  v_nvm_lock_cnt = uVar2;
  DAT_00f3f8 = 0;
  return;
}


/* ---- disassembly ----
0d12b4  mov 0xf808,0xff1c
0d12b8  mov 0xf6d8,0xff1c
0d12bc  bclr 0xfd66.0x3
0d12be  movbz r12,0xe3be
0d12c2  movbz r13,0xf3f8
0d12c6  calls 0x099064
0d12ca  movb 0xe3be,RL4
0d12ce  movb 0xf3f8,0xff1c
0d12d2  rets
*/
