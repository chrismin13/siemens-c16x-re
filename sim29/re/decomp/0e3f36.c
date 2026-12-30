// can2_ccp_tx_cb @ 0e3f36  (1 bytes)

/* GAP function (referenced by CAN2 MO3..MO5 0x7EB..0x7ED descriptors 0x90338/44/50): raises event
   bit 4 (0xFD00.4) on CCP DAQ TX confirm */

void can2_ccp_tx_cb(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar1 = DAT_00fda8;
  DAT_00fda8 = uVar1 | 0x8000;
  uVar3 = v_sched_evt_ovf;
  uVar1 = v_os_event_pend;
  uVar4 = v_sched_evt_ovf;
  v_sched_evt_ovf = uVar4 & 0xffef | uVar3 & 0x10 | uVar1 & 0x10;
  uVar2 = v_os_event_pend;
  uVar3 = v_sched_evt_en;
  uVar1 = v_os_event_pend;
  v_os_event_pend = uVar1 & 0xffef | uVar3 & 0x10;
  return;
}


/* ---- disassembly ----
*/
