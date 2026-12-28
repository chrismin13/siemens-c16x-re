// can2_rx_ind_2 @ 09c1ea  (50 bytes)

/* CAN2 message 0x280 received (table entry 2): copies 8 bytes to 0xCEE4, sets 0xFD92.6, raises
   event 7 (09c1ea). 0x280 = four wheel speeds, decoded in 0b293e */

void can2_rx_ind_2(void)

{
  ushort uVar1;
  
  DAT_00fb60 = 0x28;
  DAT_00fb62 = 2;
  can2_drv_api(0xfb60);
  uVar1 = 0;
  do {
    (&v_can2_rx2)[uVar1] = *(undefined1 *)((int3)&DAT_00fb64 + (uint3)uVar1);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  DAT_00fd92 = DAT_00fd92 | 0x40;
  v_sched_evt_overrun =
       v_sched_evt_overrun & 0xff7f | v_sched_evt_overrun & 0x80 | v_sched_evt_pend & 0x80;
  v_sched_evt_pend = v_sched_evt_pend & 0xff7f | v_sched_evt_enable & 0x80;
  return;
}


/* ---- disassembly ----
09c1ea  movb RL1,#0x28
09c1ee  movb 0xfb60,RL1
09c1f2  movb RL2,#0x2
09c1f4  movb 0xfb62,RL2
09c1f8  mov r12,#0xfb60
09c1fc  calls 0x09b834
09c200  mov r12,#0x0
09c202  LAB_09c202: movb RL1,[r12+#0xfb64]
09c206  movb [r12+#0xcee4],RL1
09c20a  add r12,#0x1
09c20c  cmp r12,#0x7
09c20e  jmpr cc_ULE,0x09c202
09c210  bset 0xfd92.0x6
09c212  bor 0xfdf8.0x7,0xfdf4.0x7
09c216  bmov 0xfdf4.0x7,0xfdf6.0x7
09c21a  rets
*/
