// obd_inh_tq_task12 @ 09ff96  (12 bytes)

/* 10 ms Q1 (task 0x12 0d2860) inhibit helper: copies 0xFD5C.12 into 0xFD22.6 */

void obd_inh_tq_task12(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd5c;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = v_mon_flags_fd22;
    v_mon_flags_fd22 = uVar1 & 0xffbf;
    return;
  }
  uVar1 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
09ff96  jnb 0xfd5c.0xc,0x09ff9e
09ff9a  bset 0xfd22.0x6
09ff9c  rets
09ff9e  LAB_09ff9e: bclr 0xfd22.0x6
09ffa0  rets
*/
