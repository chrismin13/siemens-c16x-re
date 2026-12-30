// alt_kam_flag_mirror @ 09dc02  (6 bytes)

/* Called by 09e238: mirrors KAM flag 0xFDF2.1 -> 0xFD1A.2 */

void alt_kam_flag_mirror(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_alt_ctrl_flags;
  uVar3 = v_diag_hist_flags;
  uVar2 = v_alt_ctrl_flags;
  v_alt_ctrl_flags = uVar2 & 0xfffb | ((uVar3 & 2) >> 1) << 2;
  return;
}


/* ---- disassembly ----
09dc02  bmov 0xfd1a.0x2,0xfdf2.0x1
09dc06  rets
*/
