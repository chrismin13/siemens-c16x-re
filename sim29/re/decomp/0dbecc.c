// lam_o2_rear_diag_en @ 0dbecc  (66 bytes)

/* 100 ms (via 0c49ce): updates downstream O2 diag inhibit flags 0xFD8A.10..12 from
   running/KL15/fault status */

void lam_o2_rear_diag_en(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) != 0) {
    uVar1 = DAT_00fdaa;
    if (((uVar1 & 0x1000) != 0) && (uVar1 = v_mon_flags_fd18, (uVar1 & 0x4000) == 0)) {
      uVar1 = v_o2_vss_flags;
      v_o2_vss_flags = uVar1 & 0xefff;
      uVar1 = v_air_maf_fault_flags;
      if (((uVar1 & 0x100) != 0) || (uVar1 = v_mon_flags_fd52, (uVar1 & 0x10) != 0)) {
        uVar1 = v_o2_vss_flags;
        v_o2_vss_flags = uVar1 | 0x800;
        uVar1 = v_o2_vss_flags;
        v_o2_vss_flags = uVar1 | 0x400;
        return;
      }
      uVar1 = v_o2_vss_flags;
      v_o2_vss_flags = uVar1 & 0xf7ff;
      uVar1 = DAT_00fd72;
      if (((((uVar1 & 0x100) == 0) && (uVar1 = DAT_00fd78, (uVar1 & 2) == 0)) &&
          (uVar1 = v_vss_tc_flags, (uVar1 & 0x10) == 0)) &&
         ((uVar1 = v_mon_flags_fd2c, (uVar1 & 0x40) == 0 &&
          (uVar1 = v_vid_o2_flags, (uVar1 & 0x4000) == 0)))) {
        uVar1 = v_o2_vss_flags;
        v_o2_vss_flags = uVar1 & 0xfbff;
        return;
      }
      uVar1 = v_o2_vss_flags;
      v_o2_vss_flags = uVar1 | 0x400;
      return;
    }
    uVar1 = v_o2_vss_flags;
    v_o2_vss_flags = uVar1 | 0x400;
    uVar1 = v_o2_vss_flags;
    v_o2_vss_flags = uVar1 | 0x1000;
    uVar1 = v_o2_vss_flags;
    v_o2_vss_flags = uVar1 | 0x800;
  }
  return;
}


/* ---- disassembly ----
0dbecc  jnb 0xfd30.0xf,0x0dbf0c
0dbed0  jnb 0xfdaa.0xc,0x0dbf06
0dbed4  jb 0xfd18.0xe,0x0dbf06
0dbed8  bclr 0xfd8a.0xc
0dbeda  jb 0xfd50.0x8,0x0dbf00
0dbede  jb 0xfd52.0x4,0x0dbf00
0dbee2  bclr 0xfd8a.0xb
0dbee4  jb 0xfd72.0x8,0x0dbefc
0dbee8  jb 0xfd78.0x1,0x0dbefc
0dbeec  jb 0xfd8c.0x4,0x0dbefc
0dbef0  jb 0xfd2c.0x6,0x0dbefc
0dbef4  jb 0xfd88.0xe,0x0dbefc
0dbef8  bclr 0xfd8a.0xa
0dbefa  rets
0dbefc  LAB_0dbefc: bset 0xfd8a.0xa
0dbefe  rets
0dbf00  LAB_0dbf00: bset 0xfd8a.0xb
0dbf02  bset 0xfd8a.0xa
0dbf04  rets
0dbf06  LAB_0dbf06: bset 0xfd8a.0xa
0dbf08  bset 0xfd8a.0xc
0dbf0a  bset 0xfd8a.0xb
0dbf0c  LAB_0dbf0c: rets
*/
