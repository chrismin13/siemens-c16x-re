// kwp_svc_3e_tester_pres @ 0a1f8c  (1 bytes)

/* *GAP* KWP2000 $3E TesterPresent handler (0x91866[18]): refreshes S3 session keepalive timer
   0xF818 & emits $7E response */

void kwp_svc_3e_tester_pres(void)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  
  sVar2 = v_kwp_buf_ptr;
  cVar1 = *(char *)((uint3)(sVar2 + 1U & 0x3fff) + 0xf0000);
  if (cVar1 == '\x01') {
    uVar3 = v_kwp_flags;
    v_kwp_flags = uVar3 | 0x20;
    v_kwp_tx_buf = 0x7e;
    v_kwp_tx_len = 1;
    return;
  }
  if (cVar1 == '\x02') {
    v_isotp_state = 0;
    uVar3 = v_kwp_flags;
    v_kwp_flags = uVar3 | 0x800;
    sVar2 = v_kwp_session_mask;
    if ((((sVar2 != 1) || (cVar1 = v_kwp_sec_mask, cVar1 != '\x01')) ||
        (cVar1 = DAT_00e072, cVar1 != '\0')) || (cVar1 = DAT_00e073, cVar1 == '\x02')) {
      DAT_00f818 = 0x32;
      return;
    }
  }
  else {
    v_kwp_nrc = 0x12;
  }
  return;
}


/* ---- disassembly ----
*/
