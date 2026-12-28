// can_rx_518 @ 0b0aee  (34 bytes)

/* Receives CAN message 0x518: one flag (0xFD2E.8) and two bytes (0xC77D, 0xC1FF) that only the
   creep function of the automated gearbox uses. dormant here: manual gearbox */

void can_rx_518(void)

{
  if ((v_flt_active_50 & 0x10) == 0) {
    DAT_00fdb2 = (ushort)v_can_tx_buf;
    DAT_00fd2e = DAT_00fd2e & 0xfeff | ((DAT_00fdb2 & 2) >> 1) << 8;
    v_can_tcu_temp = DAT_00d125;
    DAT_00c1ff = DAT_00d126;
  }
  return;
}


/* ---- disassembly ----
0b0aee  jb 0xfda8.0x4,0x0b0b0e
0b0af2  movbz r12,0xd124
0b0af6  mov 0xfdb2,r12
0b0afa  bmov 0xfd2e.0x8,0xfdb2.0x1
0b0afe  movb RL1,0xd125
0b0b02  movb 0xc77d,RL1
0b0b06  movb RL2,0xd126
0b0b0a  movb 0xc1ff,RL2
0b0b0e  LAB_0b0b0e: rets
*/
