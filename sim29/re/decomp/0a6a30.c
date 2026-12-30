// can_nm_kl15_on @ 0a6a30  (78 bytes)

/* KL15-on init (0ddb62): opens CAN1 NM if closed, sets 0xFD24.6, clears alive-diag faults
   0xFD22.14/.15 & 0xFD24.0/.1, seeds expected alive counters 0xE0BE/BF/C0 */

void can_nm_kl15_on(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = v_can_cat_flags_fd24;
  if ((uVar2 & 0x10) == 0) {
    DAT_00f9c8 = 0x18;
    can_nm_sm(0xf9c8);
    can_nm_monitor_config();
    can_rx_defaults_reset();
    v_can_diag_delay = c_can_diag_delay;
    uVar2 = v_can_cat_flags_fd24;
    v_can_cat_flags_fd24 = uVar2 & 0xfff7;
  }
  can_rx_flag_set_init();
  uVar2 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar2 | 0x40;
  uVar2 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar2 & 0xbfff;
  uVar2 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar2 & 0x7fff;
  uVar2 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar2 & 0xfffe;
  uVar2 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar2 & 0xfffd;
  uVar1 = DAT_00e0a6;
  DAT_00e0be = uVar1;
  uVar1 = DAT_00e09e;
  DAT_00e0bf = uVar1;
  uVar1 = DAT_00e0a8;
  DAT_00e0c0 = uVar1;
  return;
}


/* ---- disassembly ----
0a6a30  jb 0xfd24.0x4,0x0a6a56
0a6a34  movb RL4,#0x18
0a6a38  movb 0xf9c8,RL4
0a6a3c  mov r12,#0xf9c8
0a6a40  calls 0x0e5ac2
0a6a44  calla cc_UC,0x0a76ce
0a6a48  calls 0x0a4ebe
0a6a4c  movb RL4,0x1e3a
0a6a50  movb 0xe0bd,RL4
0a6a54  bclr 0xfd24.0x3
0a6a56  LAB_0a6a56: calls 0x0a6964
0a6a5a  bset 0xfd24.0x6
0a6a5c  bclr 0xfd22.0xe
0a6a5e  bclr 0xfd22.0xf
0a6a60  bclr 0xfd24.0x0
0a6a62  bclr 0xfd24.0x1
0a6a64  movb RL4,0xe0a6
0a6a68  movb 0xe0be,RL4
0a6a6c  movb RL5,0xe09e
0a6a70  movb 0xe0bf,RL5
0a6a74  movb RL3,0xe0a8
0a6a78  movb 0xe0c0,RL3
0a6a7c  rets
*/
