// nvm_adapt_block_rewrite @ 0b2190  (226 bytes)

/* immediate rewrite of the adaptive flash block (soft-timer 0x12 callback, 0xFD36.4): first asks
   the monitor chip to allow a flash write (09a2be, waits for 0xF3B2 != 1), stops
   interrupts/ADC/tick, zeroes the reset masks 0xE776/0xE778, writes the block with id (0x2DCE,0x24)
   via nvm_blk_write (0e0022), re-finds it (0e047e) and sets the active base 0xE76E/0xE770 (slot
   data, or 0x4010 default). Used by imm_diag_write_check (0b1f80) to persist a lost Car Pass
   attempt at once; NRC 0x78 pending while it runs (0x0b225e) */

void nvm_adapt_block_rewrite(void)

{
  ushort uVar1;
  
  v_can_flags = v_can_flags | 0x10;
  if ((((DAT_00fd02 & 4) == 0) || ((DAT_00fd02 & 8) != 0)) && ((v_diag_ign_flags & 0x20) != 0)) {
    DAT_00fd02 = DAT_00fd02 & 0xfff7 | 4;
    v_diag_nrc = 0x78;
    DAT_00f424 = DAT_00f424 + 4;
    return;
  }
  sys_wdm_shutdown_req();
  if (v_wdm_shutdown_state == 1) {
    DAT_00fd02 = DAT_00fd02 | 0x40;
    return;
  }
  DAT_00fd16 = DAT_00fd16 | 2;
  PSW = PSW & 0xf7ff;
  io_adc_stop();
  io_pwm_stop();
  v_nvm_reset_mask_a = 0;
  v_nvm_reset_mask_b = 0;
  nvm_blk_write(0x2dce,0x24,0);
  io_pwm_init();
  sys_hw_resume();
  if ((v_diag_ign_flags & 0x20) != 0) {
    DAT_00fd02 = DAT_00fd02 & 0xfff3;
  }
  if ((v_nvm_flags & 0x80) == 0) {
    nvm_blk_find(0x2dce,0x24);
    if (((v_nvm_flags & 0x10) == 0) || ((v_nvm_flags & 0x40) != 0)) {
      v_nvm_reset_mask_a = 0xffff;
      v_nvm_reset_mask_b = 0xffff;
      v_nvm_blk_base = 0x4010;
      v_nvm_blk_base_hi = 0;
    }
    else {
      v_nvm_reset_mask_a = 0;
      v_nvm_reset_mask_b = 0;
      v_nvm_blk_base = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      v_nvm_blk_base_hi = v_nvm_slot_page >> 2;
    }
  }
  uVar1 = v_can_flags;
  v_can_flags = v_can_flags & 0xffef;
  if ((uVar1 & 8) == 0) {
    if ((v_diag_ign_flags & 0x20) != 0) {
      v_diag_nrc = 0xa2;
      v_diag_ign_flags = v_diag_ign_flags & 0xffdf;
      return;
    }
    v_diag_resp_req = v_diag_resp_req | 2;
    diag_send_resp_3b_ae(v_diag_resp_req);
    return;
  }
  v_can_flags = uVar1 & 0xffe7;
  return;
}


/* ---- disassembly ----
0b2190  bset 0xfd36.0x4
0b2192  jnb 0xfd02.0x2,0x0b219a
0b2196  jnb 0xfd02.0x3,0x0b219e
0b219a  LAB_0b219a: jb 0xfd4a.0x5,0x0b225a
0b219e  LAB_0b219e: calls 0x09a2be
0b21a2  mov r12,0xf3b2
0b21a6  cmp r12,#0x1
0b21a8  jmpr cc_NE,0x0b21ae
0b21aa  bset 0xfd02.0x6
0b21ac  rets
0b21ae  LAB_0b21ae: bset 0xfd16.0x1
0b21b0  bclr 0xff10.0xb
0b21b2  calls 0x094166
0b21b6  calls 0x097e76
0b21ba  mov 0xe776,0xff1c
0b21be  mov 0xe778,0xff1c
0b21c2  mov r12,#0x2dce
0b21c6  mov r13,#0x24
0b21ca  mov r14,#0x0
0b21cc  calls 0x0e0022
0b21d0  calls 0x097c86
0b21d4  calls 0x097ada
0b21d8  jnb 0xfd4a.0x5,0x0b21e0
0b21dc  bclr 0xfd02.0x2
0b21de  bclr 0xfd02.0x3
0b21e0  LAB_0b21e0: jb 0xfd84.0x7,0x0b2230
0b21e4  mov r12,#0x2dce
0b21e8  mov r13,#0x24
0b21ec  calls 0x0e047e
0b21f0  jnb 0xfd84.0x4,0x0b221a
0b21f4  jb 0xfd84.0x6,0x0b221a
0b21f8  mov 0xe776,0xff1c
0b21fc  mov 0xe778,0xff1c
0b2200  mov r12,0xf68e
0b2204  mov r13,0xf690
0b2208  mov r14,r13
0b220a  shl r14,#0xe
0b220c  or r12,r14
0b220e  shr r13,#0x2
0b2210  mov 0xe76e,r12
0b2214  mov 0xe770,r13
0b2218  jmpr cc_UC,0x0b2230
0b221a  LAB_0b221a: mov 0xe776,0xff1e
0b221e  mov 0xe778,0xff1e
0b2222  mov r12,#0x4010
0b2226  mov r13,#0x0
0b2228  mov 0xe76e,r12
0b222c  mov 0xe770,r13
0b2230  LAB_0b2230: bclr 0xfd36.0x4
0b2232  jb 0xfd36.0x3,0x0b2256
0b2236  jnb 0xfd4a.0x5,0x0b2246
0b223a  movb RL1,#0xa2
0b223e  movb 0xf435,RL1
0b2242  bclr 0xfd4a.0x5
0b2244  rets
0b2246  LAB_0b2246: mov r12,#0x2
0b2248  or 0xd150,r12
0b224c  mov r12,0xd150
0b2250  calls 0x0b20e6
0b2254  rets
0b2256  LAB_0b2256: bclr 0xfd36.0x3
0b2258  rets
0b225a  LAB_0b225a: bset 0xfd02.0x2
0b225c  bclr 0xfd02.0x3
0b225e  movb RL1,#0x78
0b2262  movb 0xf435,RL1
0b2266  mov r12,0xf424
0b226a  add r12,#0x4
0b226c  mov 0xf424,r12
0b2270  rets
*/
