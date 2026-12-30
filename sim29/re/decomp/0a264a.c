// kwp_rid_fb_start @ 0a264a  (1 bytes)

/* *GAP* KWP $31 RID 0xFB start routine (table 0x9131C[1], sess=0x0003, sec=0x02) */

void kwp_rid_fb_start(void)

{
  short sVar1;
  
  sVar1 = v_kwp_buf_ptr;
  if (*(char *)((uint3)(sVar1 + 2U & 0x3fff) + 0xf0000) != '\0') {
    v_kwp_nrc = 0x22;
    return;
  }
  v_kwp_pend_sub = 0xfb;
  kwp_bootloader_req();
  return;
}


/* ---- disassembly ----
*/
