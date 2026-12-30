// kwp_svc_11_ecu_reset @ 0a125e  (1 bytes)

/* *GAP* KWP2000 $11 ECUReset handler (dispatch table 0x91866[1]): validates reset subfunction &
   triggers ECU warm/hard reset via 0a266e/0a29f6/0a2a02 */

void kwp_svc_11_ecu_reset(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  
  sVar1 = v_kwp_buf_ptr;
  if (*(char *)((uint3)(sVar1 + 1U & 0x3fff) + 0xf0000) != '\x01') {
    v_kwp_nrc = 0x12;
    return;
  }
  cVar2 = v_rpm_u8;
  if ((cVar2 == '\0') && (uVar3 = v_eng_state_flags, (uVar3 & 0x100) != 0)) {
    uVar3 = v_kwp_flags;
    v_kwp_flags = uVar3 | 0x20;
    v_kwp_tx_buf = 0x51;
    v_kwp_tx_len = 1;
    DAT_00f7d0 = 1;
    return;
  }
  v_kwp_nrc = 0x22;
  return;
}


/* ---- disassembly ----
*/
