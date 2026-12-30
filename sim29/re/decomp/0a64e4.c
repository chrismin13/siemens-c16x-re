// can_rx_212_esp_status @ 0a64e4  (1 bytes)

/* CAN1 RX 0x212 (api[6], verified gap 0a64e4..0a6595): unpacks ABS/ESP status & brake-switch /
   stability intervention flags */

void can_rx_212_esp_status(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar3 = v_sys_cfg_flags;
  if ((uVar3 & 0x200) == 0) {
    uVar1 = DAT_00c938;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_tx_flags;
    v_can_tx_flags = uVar3 & 0xffef | ((uVar5 & 0x40) >> 6) << 4;
    uVar1 = DAT_00c938;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_tx_flags;
    v_can_tx_flags = uVar3 & 0xffdf | ((uVar5 & 0x40) >> 6) << 5;
    uVar1 = DAT_00c938;
    uVar4 = PSW;
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_can_tx_flags;
    v_can_tx_flags = uVar3 & 0xffbf | uVar5 & 0x40;
    uVar3 = v_can_tx_flags;
    if ((((uVar3 & 0x10) == 0) && (uVar3 = v_can_tx_flags, (uVar3 & 0x20) == 0)) &&
       (uVar3 = v_can_tx_flags, (uVar3 & 0x40) == 0)) {
      uVar3 = v_can_rx_flags_a;
      v_can_rx_flags_a = uVar3 & 0xfdff;
    }
    else {
      uVar3 = v_can_rx_flags_a;
      v_can_rx_flags_a = uVar3 | 0x200;
    }
    bVar2 = DAT_00c93b;
    DAT_00e0ba = bVar2 >> 6;
  }
  return;
}


/* ---- disassembly ----
*/
