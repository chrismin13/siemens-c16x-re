// lam_o2_front_diag_en @ 0dbe86  (70 bytes)

/* 100 ms (via 0c4a30): updates upstream O2 diag inhibit flags 0xFD8A.5..9 from running/KL15/fault
   status */

void lam_o2_front_diag_en(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) != 0) {
    uVar1 = DAT_00fdaa;
    if ((uVar1 & 0x1000) != 0) {
      uVar1 = v_ign_coil_fault_flags;
      if (((uVar1 & 0x400) == 0) && (uVar1 = v_vid_o2_flags, (uVar1 & 0x100) == 0)) {
        uVar1 = v_o2_vss_flags;
        v_o2_vss_flags = uVar1 & 0xfdff;
      }
      else {
        uVar1 = v_o2_vss_flags;
        v_o2_vss_flags = uVar1 | 0x200;
      }
      uVar1 = v_o2_vss_flags;
      v_o2_vss_flags = uVar1 & 0xff7f;
      uVar1 = v_sys_cfg_flags;
      if ((uVar1 & 0x2000) == 0) {
        uVar1 = v_o2_vss_flags;
        v_o2_vss_flags = uVar1 & 0xffbf;
      }
      else {
        uVar1 = v_o2_vss_flags;
        v_o2_vss_flags = uVar1 | 0x40;
      }
      uVar1 = v_ign_coil_fault_flags;
      if ((uVar1 & 0x400) == 0) {
        uVar1 = v_o2_vss_flags;
        v_o2_vss_flags = uVar1 & 0xffdf;
        uVar1 = v_vid_o2_flags;
        if ((uVar1 & 0x100) == 0) {
          uVar1 = v_o2_vss_flags;
          v_o2_vss_flags = uVar1 & 0xfeff;
          return;
        }
        uVar1 = v_o2_vss_flags;
        v_o2_vss_flags = uVar1 | 0x100;
        return;
      }
      uVar1 = v_o2_vss_flags;
      v_o2_vss_flags = uVar1 | 0x20;
      uVar1 = v_o2_vss_flags;
      v_o2_vss_flags = uVar1 | 0x100;
      return;
    }
    uVar1 = v_o2_vss_flags;
    v_o2_vss_flags = uVar1 | 0x20;
    uVar1 = v_o2_vss_flags;
    v_o2_vss_flags = uVar1 | 0x80;
    uVar1 = v_o2_vss_flags;
    v_o2_vss_flags = uVar1 | 0x200;
    uVar1 = v_o2_vss_flags;
    v_o2_vss_flags = uVar1 | 0x40;
    uVar1 = v_o2_vss_flags;
    v_o2_vss_flags = uVar1 | 0x100;
  }
  return;
}


/* ---- disassembly ----
0dbe86  jnb 0xfd30.0xf,0x0dbeca
0dbe8a  jnb 0xfdaa.0xc,0x0dbec0
0dbe8e  jb 0xfdf6.0xa,0x0dbe9a
0dbe92  jb 0xfd88.0x8,0x0dbe9a
0dbe96  bclr 0xfd8a.0x9
0dbe98  jmpr cc_UC,0x0dbe9c
0dbe9a  LAB_0dbe9a: bset 0xfd8a.0x9
0dbe9c  LAB_0dbe9c: bclr 0xfd8a.0x7
0dbe9e  jb 0xfdf4.0xd,0x0dbea6
0dbea2  bclr 0xfd8a.0x6
0dbea4  jmpr cc_UC,0x0dbea8
0dbea6  LAB_0dbea6: bset 0xfd8a.0x6
0dbea8  LAB_0dbea8: jb 0xfdf6.0xa,0x0dbeba
0dbeac  bclr 0xfd8a.0x5
0dbeae  jb 0xfd88.0x8,0x0dbeb6
0dbeb2  bclr 0xfd8a.0x8
0dbeb4  rets
0dbeb6  LAB_0dbeb6: bset 0xfd8a.0x8
0dbeb8  rets
0dbeba  LAB_0dbeba: bset 0xfd8a.0x5
0dbebc  bset 0xfd8a.0x8
0dbebe  rets
0dbec0  LAB_0dbec0: bset 0xfd8a.0x5
0dbec2  bset 0xfd8a.0x7
0dbec4  bset 0xfd8a.0x9
0dbec6  bset 0xfd8a.0x6
0dbec8  bset 0xfd8a.0x8
0dbeca  LAB_0dbeca: rets
*/
