// can2_rx_ind_1 @ 09c1b8  (50 bytes)

/* CAN2 message 0x140 received (table entry 1 of 0x934C2): copies 8 bytes to 0xCEDC, sets 0xFD92.5
   and raises event 7 (09c1b8). 0x140 = torque request of ESP/traction control, decoded in 0b276c */

void can2_rx_ind_1(void)

{
  ushort uVar1;
  
  DAT_00fb60 = 0x28;
  DAT_00fb62 = 1;
  can2_drv_api(0xfb60);
  uVar1 = 0;
  do {
    (&v_can2_rx1)[uVar1] = *(undefined1 *)((int3)&DAT_00fb64 + (uint3)uVar1);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  DAT_00fd92 = DAT_00fd92 | 0x20;
  v_sched_evt_overrun =
       v_sched_evt_overrun & 0xff7f | v_sched_evt_overrun & 0x80 | v_sched_evt_pend & 0x80;
  v_sched_evt_pend = v_sched_evt_pend & 0xff7f | v_sched_evt_enable & 0x80;
  return;
}


/* ---- disassembly ----
09c1b8  movb RL1,#0x28
09c1bc  movb 0xfb60,RL1
09c1c0  movb RL2,#0x1
09c1c2  movb 0xfb62,RL2
09c1c6  mov r12,#0xfb60
09c1ca  calls 0x09b834
09c1ce  mov r12,#0x0
09c1d0  LAB_09c1d0: movb RL1,[r12+#0xfb64]
09c1d4  movb [r12+#0xcedc],RL1
09c1d8  add r12,#0x1
09c1da  cmp r12,#0x7
09c1dc  jmpr cc_ULE,0x09c1d0
09c1de  bset 0xfd92.0x5
09c1e0  bor 0xfdf8.0x7,0xfdf4.0x7
09c1e4  bmov 0xfdf4.0x7,0xfdf6.0x7
09c1e8  rets
*/
