// inj_stage_diag_inh_upd @ 0affd2  (24 bytes)

/* Called by inj_stage_diag: ORs monitor/fault flags 0xFD58.12, 0xFDF6.14/15, 0xFD5C.12 -> 0xFD3E.15
    */

void inj_stage_diag_inh_upd(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_enable_flags;
  if (((((uVar1 & 0x1000) == 0) && (uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x4000) == 0)) &&
      (uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x8000) == 0)) &&
     (uVar1 = v_mon_flags_fd5c, (uVar1 & 0x1000) == 0)) {
    uVar1 = v_inj_cut_flags;
    v_inj_cut_flags = uVar1 & 0x7fff;
    return;
  }
  uVar1 = v_inj_cut_flags;
  v_inj_cut_flags = uVar1 | 0x8000;
  return;
}


/* ---- disassembly ----
0affd2  jb 0xfd58.0xc,0x0affe2
0affd6  jb 0xfdf6.0xe,0x0affe2
0affda  jb 0xfdf6.0xf,0x0affe2
0affde  jnb 0xfd5c.0xc,0x0affe6
0affe2  LAB_0affe2: bset 0xfd3e.0xf
0affe4  rets
0affe6  LAB_0affe6: bclr 0xfd3e.0xf
0affe8  rets
*/
