// kwp_svc_36_xfer_data @ 0a1f34  (1 bytes)

/* *GAP* KWP2000 $36 TransferData handler (0x91866[16], session 2, sec 0x06): streams 0x87-byte
   upload/download blocks (calls 0a297e for upload) */

void kwp_svc_36_xfer_data(void)

{
  ushort uVar1;
  
  uVar1 = v_kwp_flags;
  if ((uVar1 & 0x200) == 0) {
    v_kwp_nrc = 0x22;
    return;
  }
  uVar1 = v_kwp_xfer_flags;
  if ((uVar1 & 1) != 0) {
    v_kwp_nrc = 0x72;
    return;
  }
  kwp_upload_chunk_send();
  return;
}


/* ---- disassembly ----
*/
