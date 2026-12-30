// can_nm_boot_init @ 0a6a04  (44 bytes)

/* Boot init (0dd90c): sets 0xFD24.4/.6, opens CAN1 NM (can_nm_sm 0e5ac2 code 0x18), configures
   monitored IDs (0a76ce), resets RX defaults (0a4ebe), reloads diag delay 0xE0BD=0xF1E3A */

void can_nm_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 | 0x10;
  DAT_00f9c8 = 0x18;
  can_nm_sm(0xf9c8);
  can_nm_monitor_config();
  can_rx_defaults_reset();
  can_rx_flag_set_init();
  v_can_diag_delay = c_can_diag_delay;
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 & 0xfff7;
  uVar1 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0a6a04  bset 0xfd24.0x4
0a6a06  movb RL4,#0x18
0a6a0a  movb 0xf9c8,RL4
0a6a0e  mov r12,#0xf9c8
0a6a12  calls 0x0e5ac2
0a6a16  calla cc_UC,0x0a76ce
0a6a1a  calls 0x0a4ebe
0a6a1e  calls 0x0a6964
0a6a22  movb RL4,0x1e3a
0a6a26  movb 0xe0bd,RL4
0a6a2a  bclr 0xfd24.0x3
0a6a2c  bset 0xfd24.0x6
0a6a2e  rets
*/
