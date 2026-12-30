// kwp_svc_28_comm_ctrl @ 0a1ab4  (1 bytes)

/* *GAP* KWP2000 $28 CommunicationControl handler (0x91866[9]): enables/disables normal CAN message
   TX/RX for diagnostic/flash sessions */

void kwp_svc_28_comm_ctrl(void)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  
  cVar1 = v_rpm_u8;
  if ((cVar1 != '\0') || (uVar3 = v_eng_state_flags, (uVar3 & 0x100) == 0)) {
    v_kwp_nrc = 0x22;
    return;
  }
  sVar2 = v_kwp_buf_ptr;
  if (*(char *)((uint3)(sVar2 + 1U & 0x3fff) + 0xf0000) != '\x01') {
    v_kwp_nrc = 0x12;
    return;
  }
  if (*(char *)((uint3)(sVar2 + 3U & 0x3fff) + 0xf0000) == '\x01') {
    sVar2 = v_kwp_buf_ptr;
    cVar1 = *(char *)((uint3)(sVar2 + 2U & 0x3fff) + 0xf0000);
    if (cVar1 == '\0') {
      DAT_00e072 = 0;
      uVar3 = v_kwp_flags;
      v_kwp_flags = uVar3 | 0x20;
      v_kwp_tx_buf = 0x68;
      v_kwp_tx_len = 1;
      return;
    }
    if (cVar1 != '\x01') {
      v_kwp_nrc = 0x31;
      return;
    }
    DAT_00e072 = 1;
    uVar3 = v_kwp_flags;
    v_kwp_flags = uVar3 | 0x20;
    v_kwp_tx_buf = 0x68;
    v_kwp_tx_len = 1;
    return;
  }
  if (*(char *)((uint3)(sVar2 + 3U & 0x3fff) + 0xf0000) == '\x02') {
    uVar3 = v_kwp_flags;
    v_kwp_flags = uVar3 | 0x20;
    v_kwp_tx_buf = 0x68;
    v_kwp_tx_len = 1;
    return;
  }
  v_kwp_nrc = 0x31;
  return;
}


/* ---- disassembly ----
*/
