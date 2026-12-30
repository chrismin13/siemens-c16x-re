// kwp_b1_00b2_handler @ 0a2900  (1 bytes)

/* *GAP* KWP $B1 sub-ID 0x00B2 handler (table 0x9180C[0], sess 0x0201, sec 0x06) */

void kwp_b1_00b2_handler(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = v_kwp_buf_ptr;
  v_kwp_buf_ptr = uVar2 - 3;
  cVar1 = *(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
  if (cVar1 == '\x01') {
    kwp_reset_mode1_req();
  }
  else if (cVar1 == '\x02') {
    kwp_reset_mode2_req();
  }
  v_kwp_nrc = 0x22;
  return;
}


/* ---- disassembly ----
*/
