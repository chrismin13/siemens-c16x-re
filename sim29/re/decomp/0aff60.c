// ign_can_fault_flag_upd @ 0aff60  (30 bytes)

/* Called by ign_can_fault_diag_100ms: ORs fault flags 0xFDF4.8/10/12 -> 0xFD38.11 */

void ign_can_fault_flag_upd(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = v_sys_cfg_flags;
  if ((((uVar2 & 0x400) == 0) && (uVar2 = v_sys_cfg_flags, (uVar2 & 0x1000) == 0)) &&
     (uVar2 = v_sys_cfg_flags, (uVar2 & 0x100) == 0)) {
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf;
  }
  else {
    uVar2 = PSW;
    PSW = uVar2 | 0x40;
  }
  uVar1 = v_ign_flags_a;
  uVar3 = PSW;
  uVar2 = v_ign_flags_a;
  v_ign_flags_a = uVar2 & 0xf7ff | ((uVar3 & 0x40) >> 6) << 0xb;
  return;
}


/* ---- disassembly ----
0aff60  jb 0xfdf4.0xa,0x0aff72
0aff64  jmpr cc_UC,0x0aff66
0aff66  LAB_0aff66: jb 0xfdf4.0xc,0x0aff72
0aff6a  jmpr cc_UC,0x0aff6c
0aff6c  LAB_0aff6c: jb 0xfdf4.0x8,0x0aff72
0aff70  jmpr cc_UC,0x0aff76
0aff72  LAB_0aff72: bset 0xff10.0x6
0aff74  jmpr cc_UC,0x0aff78
0aff76  LAB_0aff76: bclr 0xff10.0x6
0aff78  LAB_0aff78: bmov 0xfd38.0xb,0xff10.0x6
0aff7c  rets
*/
