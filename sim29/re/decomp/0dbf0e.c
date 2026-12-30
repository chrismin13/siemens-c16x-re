// lam_o2_diag_init_kl15 @ 0dbf0e  (18 bytes)

/* KL15-on init (0ddb62): sets O2 diag inhibit bits 0xFD8A.5..9 and clears 0xFD8A.10..12 */

void lam_o2_diag_init_kl15(void)

{
  ushort uVar1;
  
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
  uVar1 = v_o2_vss_flags;
  v_o2_vss_flags = uVar1 & 0xfbff;
  uVar1 = v_o2_vss_flags;
  v_o2_vss_flags = uVar1 & 0xefff;
  uVar1 = v_o2_vss_flags;
  v_o2_vss_flags = uVar1 & 0xf7ff;
  return;
}


/* ---- disassembly ----
0dbf0e  bset 0xfd8a.0x5
0dbf10  bset 0xfd8a.0x7
0dbf12  bset 0xfd8a.0x9
0dbf14  bset 0xfd8a.0x6
0dbf16  bset 0xfd8a.0x8
0dbf18  bclr 0xfd8a.0xa
0dbf1a  bclr 0xfd8a.0xc
0dbf1c  bclr 0xfd8a.0xb
0dbf1e  rets
*/
