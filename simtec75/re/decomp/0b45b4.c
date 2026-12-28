// cru_switch_init @ 0b45b4  (76 bytes)

/* resets 0xC7E0=0, 0xC7DC=1; heals fault ids 0x0C/0x0D (P0570/P0569); sets cancel-fault mask 0xC7DF
   from c_cru_config (0x30 if bit14, 0x20 if bit0, else 0x10) */

void cru_switch_init(void)

{
  v_cru_switch_state = 0;
  v_cru_switch_cmd = 1;
  obd_fault_heal(0xc);
  v_flt_present_bits = v_flt_present_bits & 0xefff | ((v_flt_status_tmp & 2) >> 1) << 0xc;
  obd_fault_heal(0xd);
  v_flt_present_bits = v_flt_present_bits & 0xdfff | ((v_flt_status_tmp & 2) >> 1) << 0xd;
  if ((c_cru_config & 0x4000) != 0) {
    v_cru_cancel_flt_mask = 0x30;
    return;
  }
  if ((c_cru_config & 1) == 0) {
    v_cru_cancel_flt_mask = 0x10;
    return;
  }
  v_cru_cancel_flt_mask = 0x20;
  return;
}


/* ---- disassembly ----
0b45b4  movb 0xc7e0,0xff1c
0b45b8  movb RL1,#0x1
0b45ba  movb 0xc7dc,RL1
0b45be  mov r12,#0xc
0b45c0  calls 0x0b7548
0b45c4  bmov 0xfd9e.0xc,0xfd9c.0x1
0b45c8  mov r12,#0xd
0b45ca  calls 0x0b7548
0b45ce  bmov 0xfd9e.0xd,0xfd9c.0x1
0b45d2  mov r12,0x530
0b45d6  jnb r12.0xe,0x0b45e4
0b45da  movb RL1,#0x30
0b45de  movb 0xc7df,RL1
0b45e2  rets
0b45e4  LAB_0b45e4: mov r12,0x530
0b45e8  jnb r12.0x0,0x0b45f6
0b45ec  movb RL1,#0x20
0b45f0  movb 0xc7df,RL1
0b45f4  rets
0b45f6  LAB_0b45f6: movb RL1,#0x10
0b45fa  movb 0xc7df,RL1
0b45fe  rets
*/
