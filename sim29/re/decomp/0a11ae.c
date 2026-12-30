// kwp_svc_10_start_session @ 0a11ae  (1 bytes)

/* *GAP* KWP2000 $10 StartDiagnosticSession handler (dispatch table 0x91866[0]): switches diagnostic
   session 0xC108 (default/prog/extended/dev); triggers bootloader entry 0a266e on programming
   session */

void kwp_svc_10_start_session(void)

{
  char cVar1;
  short sVar2;
  short sVar3;
  byte bVar4;
  ushort uVar5;
  
  sVar2 = v_kwp_buf_ptr;
  cVar1 = *(char *)((uint3)(sVar2 + 1U & 0x3fff) + 0xf0000);
  if (cVar1 == -0x7f) {
    sVar3 = v_kwp_session_mask;
    if (sVar3 != 1) {
      DAT_00f7d0 = 1;
      v_kwp_session_mask = 1;
      v_kwp_sec_mask = 1;
      UNK_00c062 = 0;
    }
  }
  else if (cVar1 == -0x7b) {
    uVar5 = DAT_00fdaa;
    if ((((uVar5 & 0x1000) == 0) || (cVar1 = v_rpm_u8, cVar1 != '\0')) ||
       (uVar5 = v_eng_state_flags, (uVar5 & 0x100) == 0)) {
      v_kwp_nrc = 0x22;
      return;
    }
    v_kwp_session_mask = 2;
  }
  else if (cVar1 == -0x79) {
    uVar5 = DAT_00fdaa;
    if (((uVar5 & 0x1000) == 0) ||
       ((bVar4 = v_vss_kmh, DAT_0f21d9 <= bVar4 && (uVar5 = v_vss_tc_flags, (uVar5 & 0x10) == 0))))
    {
      v_kwp_nrc = 0x22;
      return;
    }
    v_kwp_session_mask = 4;
  }
  else {
    if (cVar1 != -6) {
      v_kwp_nrc = 0x12;
      return;
    }
    v_kwp_session_mask = 8;
  }
  uVar5 = v_kwp_flags;
  v_kwp_flags = uVar5 | 0x20;
  DAT_00c171 = *(undefined1 *)((uint3)(sVar2 + 1U & 0x3fff) + 0xf0000);
  v_kwp_tx_buf = 0x50;
  v_kwp_tx_len = 2;
  return;
}


/* ---- disassembly ----
*/
