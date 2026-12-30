// can2_ccp_rx_cb @ 0e3ece  (1 bytes)

/* GAP function (referenced by CAN2 MO1 0x7E8 descriptor 0x90320): reads received CCP CRO frame into
   0xE568 and raises event bit 4 (0xFD00.4) */

void can2_ccp_rx_cb(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  DAT_00e6c0 = 0x28;
  DAT_00e6c2 = 0;
  can2_drv_api(0xe6c0);
  uVar1 = UNK_00e6c3;
  DAT_00e568 = uVar1;
  uVar1 = DAT_00e6c4._0_1_;
  v_ccp_cro_buf = uVar1;
  uVar1 = DAT_00e6c4._1_1_;
  DAT_00e561 = uVar1;
  uVar1 = UNK_00e6c6;
  DAT_00e562 = uVar1;
  uVar1 = UNK_00e6c7;
  DAT_00e563 = uVar1;
  uVar1 = UNK_00e6c8;
  UNK_00e564 = uVar1;
  uVar1 = UNK_00e6c9;
  UNK_00e565 = uVar1;
  uVar1 = UNK_00e6ca;
  UNK_00e566 = uVar1;
  uVar1 = UNK_00e6cb;
  UNK_00e567 = uVar1;
  uVar2 = DAT_00fda8;
  DAT_00fda8 = uVar2 | 0x4000;
  uVar4 = v_sched_evt_ovf;
  uVar2 = v_os_event_pend;
  uVar5 = v_sched_evt_ovf;
  v_sched_evt_ovf = uVar5 & 0xffef | uVar4 & 0x10 | uVar2 & 0x10;
  uVar3 = v_os_event_pend;
  uVar4 = v_sched_evt_en;
  uVar2 = v_os_event_pend;
  v_os_event_pend = uVar2 & 0xffef | uVar4 & 0x10;
  return;
}


/* ---- disassembly ----
*/
