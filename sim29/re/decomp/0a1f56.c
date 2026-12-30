// kwp_svc_37_xfer_exit @ 0a1f56  (1 bytes)

/* *GAP* KWP2000 $37 RequestTransferExit handler (0x91866[17], session 2, sec 0x06): closes active
   $34/$35 transfer session */

void kwp_svc_37_xfer_exit(void)

{
  ushort uVar1;
  
  uVar1 = v_kwp_flags;
  if ((uVar1 & 0x200) == 0) {
    v_kwp_nrc = 0x22;
    return;
  }
  uVar1 = v_kwp_xfer_flags;
  if ((uVar1 & 1) == 0) {
    v_kwp_nrc = 0x72;
  }
  else {
    v_kwp_nrc = 0xff;
    v_kwp_tx_len = 1;
    v_kwp_tx_buf = 0x77;
    uVar1 = v_kwp_flags;
    v_kwp_flags = uVar1 | 0x20;
  }
  uVar1 = v_kwp_xfer_flags;
  v_kwp_xfer_flags = uVar1 & 0xfffe;
  uVar1 = v_kwp_flags;
  v_kwp_flags = uVar1 & 0xfdff;
  return;
}


/* ---- disassembly ----
*/
