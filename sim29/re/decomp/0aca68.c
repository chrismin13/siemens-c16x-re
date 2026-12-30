// io_fpump_odrv_inh_clr @ 0aca68  (4 bytes)

/* Clears fuel-pump output-stage diag inhibit flag 0xFD2E.15 (called by 0acb7e) */

void io_fpump_odrv_inh_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_thst_fpump_flags;
  v_thst_fpump_flags = uVar1 & 0x7fff;
  return;
}


/* ---- disassembly ----
0aca68  bclr 0xfd2e.0xf
0aca6a  rets
*/
