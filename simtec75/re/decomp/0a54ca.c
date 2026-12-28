// mon_err_init @ 0a54ca  (6 bytes)

/* clears global monitoring error flag 0xFD94.7 and sets complement 0xFDFE.11 */

void mon_err_init(void)

{
  v_mon_status = v_mon_status & 0xff7f;
  DAT_00fdfe = DAT_00fdfe | 0x800;
  return;
}


/* ---- disassembly ----
0a54ca  bclr 0xfd94.0x7
0a54cc  bset 0xfdfe.0xb
0a54ce  rets
*/
