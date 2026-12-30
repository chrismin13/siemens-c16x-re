// can_rx_275_cruise_sw @ 0a6044  (1 bytes)

/* CAN1 RX 0x275 (api[3], verified gap 0a6044..0a61cf): unpacks steering-wheel cruise control switch
   pairs & alive counter 0xE0A8 into 0xC948/0xC94A/0xC946 and calls cruise switch diag 0a73c2/0a756e
    */

void can_rx_275_cruise_sw(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar3 = v_sys_cfg_flags;
  if ((uVar3 & 0x400) == 0) {
    bVar1 = DAT_00c938;
    DAT_00e0a8 = bVar1 >> 5;
    uVar2 = DAT_00c939;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_rx_flags_b;
    v_can_rx_flags_b = uVar3 & 0xfffe | (uVar5 & 0x40) >> 6;
    uVar2 = DAT_00c939;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_rx_flags_b;
    v_can_rx_flags_b = uVar3 & 0xfffd | ((uVar5 & 0x40) >> 6) << 1;
    uVar2 = DAT_00c939;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_rx_flags_b;
    v_can_rx_flags_b = uVar3 & 0xfffb | ((uVar5 & 0x40) >> 6) << 2;
    uVar2 = DAT_00c939;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_rx_flags_b;
    v_can_rx_flags_b = uVar3 & 0xff7f | ((uVar5 & 0x40) >> 6) << 7;
    uVar2 = DAT_00c939;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_rx_flags_b;
    v_can_rx_flags_b = uVar3 & 0xbfff | ((uVar5 & 0x40) >> 6) << 0xe;
    uVar2 = DAT_00c93a;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_rx_flags_b;
    v_can_rx_flags_b = uVar3 & 0x7fff | ((uVar5 & 0x40) >> 6) << 0xf;
    uVar2 = DAT_00c93a;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_rx_flags_c;
    v_can_rx_flags_c = uVar3 & 0xfffe | (uVar5 & 0x40) >> 6;
    uVar2 = DAT_00c93a;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_rx_flags_c;
    v_can_rx_flags_c = uVar3 & 0xfffd | ((uVar5 & 0x40) >> 6) << 1;
    uVar2 = DAT_00c93a;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_rx_flags_a;
    v_can_rx_flags_a = uVar3 & 0xffdf | ((uVar5 & 0x40) >> 6) << 5;
    uVar2 = DAT_00c93a;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_rx_flags_a;
    v_can_rx_flags_a = uVar3 & 0xff7f | ((uVar5 & 0x40) >> 6) << 7;
  }
  can_diag_275_cruise_alive();
  can_diag_275_cruise_plaus();
  return;
}


/* ---- disassembly ----
*/
