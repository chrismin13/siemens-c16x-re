// sys_powerdown_hooks @ 0d1460  (72 bytes)

/* ECU power-down shutdown dispatcher called from task 0x18 (0d1318) before main relay off; invokes
   11 subsystem save/shutdown hooks (0a7a56/099b1c gated on dev flag 0xFD96.9, 09b040 on 0xFDFE.0)
    */

void sys_powerdown_hooks(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar1 = DAT_00fd96;
  if (((byte)((ushort)uVar1 >> 8) & 2) == 2) {
    cool_fan_nvm_powerdown();
  }
  air_adapt_powerdown_save();
  can_nm_powerdown();
  can_app_powerdown();
  obd_powerdown_hook();
  io_main_rly_powerdown();
  uVar2 = v_imm_sec_flags;
  if ((uVar2 & 1) != 0) {
    sys_adapt_reset_trigger();
  }
  nvm_powerdown_save_mgr(0);
  kwp_sec_lockout_powerdown();
  sys_warm_ram_clear();
  uVar1 = DAT_00fd96;
  if (((byte)((ushort)uVar1 >> 8) & 2) == 2) {
    nvm_cal_vid_flush();
  }
  return;
}


/* ---- disassembly ----
0d1460  movb RL4,#0x0
0d1462  bmov r4.0x0,0xfd96.0x9
0d1466  cmpb RL4,#0x1
0d1468  jmpr cc_NE,0x0d146e
0d146a  calls 0x0a7a56
0d146e  LAB_0d146e: calls 0x0c8378
0d1472  calls 0x0a6a9c
0d1476  calls 0x0a4e68
0d147a  calls 0x0b0398
0d147e  calls 0x0a09de
0d1482  jnb 0xfdfe.0x0,0x0d148a
0d1486  calls 0x09b040
0d148a  LAB_0d148a: mov r12,#0x0
0d148c  calls 0x0cdac4
0d1490  calls 0x0a21be
0d1494  calls 0x09ad56
0d1498  movb RL4,#0x0
0d149a  bmov r4.0x0,0xfd96.0x9
0d149e  cmpb RL4,#0x1
0d14a0  jmpr cc_NE,0x0d14a6
0d14a2  calls 0x099b1c
0d14a6  LAB_0d14a6: rets
*/
