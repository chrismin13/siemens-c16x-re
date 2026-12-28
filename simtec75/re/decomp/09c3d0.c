// ccp_dto_tx_conf @ 09c3d0  (12 bytes)

/* A measurement frame (CAN2 0x707) that asked for confirmation has been sent: sets 0xFD92.3 and
   raises event 11, so ccp_event_task queues ccp_daq_retry (09c3d0). Sent callback of table entry 6,
   program 0x934C2. Dormant here: only with a calibration tool on CAN2 */

void ccp_dto_tx_conf(void)

{
  DAT_00fd92 = DAT_00fd92 | 8;
  v_sched_evt_overrun =
       v_sched_evt_overrun & 0xf7ff | v_sched_evt_overrun & 0x800 | v_sched_evt_pend & 0x800;
  v_sched_evt_pend = v_sched_evt_pend & 0xf7ff | v_sched_evt_enable & 0x800;
  return;
}


/* ---- disassembly ----
09c3d0  bset 0xfd92.0x3
09c3d2  bor 0xfdf8.0xb,0xfdf4.0xb
09c3d6  bmov 0xfdf4.0xb,0xfdf6.0xb
09c3da  rets
*/
