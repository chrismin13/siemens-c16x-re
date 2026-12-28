// can2_rx_ind_4 @ 09c256  (50 bytes)

/* CAN2 message 0x290 received (table entry 4): copies 8 bytes to 0xCEF4, sets 0xFD92.8, raises
   event 7 (09c256). 0x290 = pulse counters of the two rear wheels, decoded in 0b29d0 */

void can2_rx_ind_4(void)

{
  ushort uVar1;
  
  DAT_00fb60 = 0x28;
  DAT_00fb62 = 4;
  can2_drv_api(0xfb60);
  uVar1 = 0;
  do {
    (&v_can2_rx4)[uVar1] = *(undefined1 *)((int3)&DAT_00fb64 + (uint3)uVar1);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  DAT_00fd92 = DAT_00fd92 | 0x100;
  v_sched_evt_overrun =
       v_sched_evt_overrun & 0xff7f | v_sched_evt_overrun & 0x80 | v_sched_evt_pend & 0x80;
  v_sched_evt_pend = v_sched_evt_pend & 0xff7f | v_sched_evt_enable & 0x80;
  return;
}


/* ---- disassembly ----
09c256  movb RL1,#0x28
09c25a  movb 0xfb60,RL1
09c25e  movb RL2,#0x4
09c260  movb 0xfb62,RL2
09c264  mov r12,#0xfb60
09c268  calls 0x09b834
09c26c  mov r12,#0x0
09c26e  LAB_09c26e: movb RL1,[r12+#0xfb64]
09c272  movb [r12+#0xcef4],RL1
09c276  add r12,#0x1
09c278  cmp r12,#0x7
09c27a  jmpr cc_ULE,0x09c26e
09c27c  bset 0xfd92.0x8
09c27e  bor 0xfdf8.0x7,0xfdf4.0x7
09c282  bmov 0xfdf4.0x7,0xfdf6.0x7
09c286  rets
*/
