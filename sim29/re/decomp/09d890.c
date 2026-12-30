// ac_relay_diag_inhibit_cp @ 09d890  (6 bytes)

/* Called by 09d44e: mirrors inhibit flag v_mon_flags_fd5c.12 -> v_mon_flags_fd18.13 */

void ac_relay_diag_inhibit_cp(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_mon_flags_fd18;
  uVar3 = v_mon_flags_fd5c;
  uVar2 = v_mon_flags_fd18;
  v_mon_flags_fd18 = uVar2 & 0xdfff | ((uVar3 & 0x1000) >> 0xc) << 0xd;
  return;
}


/* ---- disassembly ----
09d890  bmov 0xfd18.0xd,0xfd5c.0xc
09d894  rets
*/
