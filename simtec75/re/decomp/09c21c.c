// can2_rx_ind_3 @ 09c21c  (58 bytes)

/* CAN2 message 0x383 received (table entry 3): copies 8 bytes to 0xCEEC, sets 0xFD92.7, reloads the
   "ABS/ESP is there" time limit 0xCEFC = 25 x 10 ms, raises event 7 (09c21c). 0x383 = ESP status,
   decoded in 0b29a4. CORRECTS "wheel speeds" */

void can2_rx_ind_3(void)

{
  ushort uVar1;
  
  DAT_00fb60 = 0x28;
  DAT_00fb62 = 3;
  can2_drv_api(0xfb60);
  uVar1 = 0;
  do {
    (&v_can2_rx3)[uVar1] = *(undefined1 *)((int3)&DAT_00fb64 + (uint3)uVar1);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  DAT_00fd92 = DAT_00fd92 | 0x80;
  DAT_00cefc = 0x19;
  v_sched_evt_overrun =
       v_sched_evt_overrun & 0xff7f | v_sched_evt_overrun & 0x80 | v_sched_evt_pend & 0x80;
  v_sched_evt_pend = v_sched_evt_pend & 0xff7f | v_sched_evt_enable & 0x80;
  return;
}


/* ---- disassembly ----
09c21c  movb RL1,#0x28
09c220  movb 0xfb60,RL1
09c224  movb RL2,#0x3
09c226  movb 0xfb62,RL2
09c22a  mov r12,#0xfb60
09c22e  calls 0x09b834
09c232  mov r12,#0x0
09c234  LAB_09c234: movb RL1,[r12+#0xfb64]
09c238  movb [r12+#0xceec],RL1
09c23c  add r12,#0x1
09c23e  cmp r12,#0x7
09c240  jmpr cc_ULE,0x09c234
09c242  bset 0xfd92.0x7
09c244  movb RL1,#0x19
09c248  movb 0xcefc,RL1
09c24c  bor 0xfdf8.0x7,0xfdf4.0x7
09c250  bmov 0xfdf4.0x7,0xfdf6.0x7
09c254  rets
*/
