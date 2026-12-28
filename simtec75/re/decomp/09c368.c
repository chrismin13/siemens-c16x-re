// ccp_cro_rx_ind @ 09c368  (104 bytes)

/* GAP function (CAN2 rx callback): CCP CRO -> 0xF9D0[8], DLC 0xF9D8, FD92.2, raise event 11
   (ccp_event_task) */

void ccp_cro_rx_ind(void)

{
  DAT_00fb60 = 0x28;
  DAT_00fb62 = 0;
  can2_drv_api(0xfb60);
  DAT_00f9d8 = DAT_00fb63;
  v_ccp_cro = (undefined1)DAT_00fb64;
  DAT_00f9d1 = DAT_00fb64._1_1_;
  DAT_00f9d2 = DAT_00fb66;
  DAT_00f9d3 = DAT_00fb67;
  DAT_00f9d4 = DAT_00fb68;
  DAT_00f9d5 = DAT_00fb69;
  DAT_00f9d6 = DAT_00fb6a;
  DAT_00f9d7 = DAT_00fb6b;
  DAT_00fd92 = DAT_00fd92 | 4;
  v_sched_evt_overrun =
       v_sched_evt_overrun & 0xf7ff | v_sched_evt_overrun & 0x800 | v_sched_evt_pend & 0x800;
  v_sched_evt_pend = v_sched_evt_pend & 0xf7ff | v_sched_evt_enable & 0x800;
  return;
}


/* ---- disassembly ----
09c368  movb RL1,#0x28
09c36c  movb 0xfb60,RL1
09c370  movb 0xfb62,0xff1c
09c374  mov r12,#0xfb60
09c378  calls 0x09b834
09c37c  movb RL1,0xfb63
09c380  movb 0xf9d8,RL1
09c384  movb RL2,0xfb64
09c388  movb 0xf9d0,RL2
09c38c  movb RL3,0xfb65
09c390  movb 0xf9d1,RL3
09c394  movb RL4,0xfb66
09c398  movb 0xf9d2,RL4
09c39c  movb RL5,0xfb67
09c3a0  movb 0xf9d3,RL5
09c3a4  movb RL1,0xfb68
09c3a8  movb 0xf9d4,RL1
09c3ac  movb RL1,0xfb69
09c3b0  movb 0xf9d5,RL1
09c3b4  movb RL1,0xfb6a
09c3b8  movb 0xf9d6,RL1
09c3bc  movb RL1,0xfb6b
09c3c0  movb 0xf9d7,RL1
09c3c4  bset 0xfd92.0x2
09c3c6  bor 0xfdf8.0xb,0xfdf4.0xb
09c3ca  bmov 0xfdf4.0xb,0xfdf6.0xb
09c3ce  rets
*/
