// kwp_svc_14_clear_dtc @ 0a13d4  (1 bytes)

/* *GAP* KWP2000 $14 ClearDiagnosticInformation handler (0x91866[3]): clears fault memory & emits
   positive response $54 */

void kwp_svc_14_clear_dtc(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uStack_2;
  
  sVar1 = v_kwp_buf_ptr;
  kwp_memcpy_rev((short)&uStack_2 + 1,sVar1 + 1,2);
  if (uStack_2 == -0x100) {
    obd_dtc_clear_svc(1);
    diag_hist_on_dtc_clear(1);
    uVar2 = v_kwp_flags;
    v_kwp_flags = uVar2 | 0x20;
    v_kwp_tx_buf = 0x54;
    sVar1 = v_kwp_buf_ptr;
    lib_memcpy_near(0xc171,sVar1 + 1,2);
    v_kwp_tx_len = 3;
  }
  else {
    v_kwp_nrc = 0x31;
  }
  return;
}


/* ---- disassembly ----
*/
