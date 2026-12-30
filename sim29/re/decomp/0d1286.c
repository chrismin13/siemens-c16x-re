// sys_powerdown_kl15_off @ 0d1286  (46 bytes)

/* KL15 off hook (0ddc80): arms 100 ms timer 1 (0xF808) with 1 (immediate 0xFD66.4), 0xF1E9A (10 s
   WDM fault before start), or 0xF1E98 (10 s normal after-run, sets 0xFD66.3) */

void sys_powerdown_kl15_off(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_ped_flags2;
  if ((uVar1 & 0x10) != 0) {
    v_tmr_100ms_1_pwrdn = 1;
    return;
  }
  uVar1 = v_mon_ped_flags2;
  if (((uVar1 & 0x40) == 0) && (uVar1 = v_mon_wdm_flags, (uVar1 & 8) != 0)) {
    v_tmr_100ms_1_pwrdn = c_pwrdn_wdm_t;
    uVar1 = v_mon_ped_flags2;
    v_mon_ped_flags2 = uVar1 | 0x20;
    return;
  }
  v_tmr_100ms_1_pwrdn = c_pwrdn_afterrun_t;
  uVar1 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar1 & 0xffdf;
  uVar1 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar1 | 8;
  return;
}


/* ---- disassembly ----
0d1286  jnb 0xfd66.0x4,0x0d1292
0d128a  mov r4,#0x1
0d128c  mov 0xf808,r4
0d1290  rets
0d1292  LAB_0d1292: jb 0xfd66.0x6,0x0d12a6
0d1296  jnb 0xfd9a.0x3,0x0d12a6
0d129a  mov r4,0x1e9a
0d129e  mov 0xf808,r4
0d12a2  bset 0xfd66.0x5
0d12a4  rets
0d12a6  LAB_0d12a6: mov r4,0x1e98
0d12aa  mov 0xf808,r4
0d12ae  bclr 0xfd66.0x5
0d12b0  bset 0xfd66.0x3
0d12b2  rets
*/
