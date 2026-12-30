// cool_thst_diag_inh_upd @ 0ac3ea  (6 bytes)

/* Copies monitor flag 0xFD5C.12 -> thermostat diag inhibit bit 0xFD2E.7 (called by 0ac066) */

void cool_thst_diag_inh_upd(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_thst_fpump_flags;
  uVar3 = v_mon_flags_fd5c;
  uVar2 = v_thst_fpump_flags;
  v_thst_fpump_flags = uVar2 & 0xff7f | ((uVar3 & 0x1000) >> 0xc) << 7;
  return;
}


/* ---- disassembly ----
0ac3ea  bmov 0xfd2e.0x7,0xfd5c.0xc
0ac3ee  rets
*/
