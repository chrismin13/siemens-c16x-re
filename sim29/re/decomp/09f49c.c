// diag_hist_counters_clear @ 09f49c  (80 bytes)

/* Helper (09f34a): clears history status bits 0xFDF2.4..14, DTC/clear counters 0xC202/3/5/6, and
   both 5-entry event timestamp rings 0xC29A..0xC2A2 & 0xC2A4..0xC2AC */

void diag_hist_counters_clear(void)

{
  ushort uVar1;
  
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xffef;
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xffdf;
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xffbf;
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xff7f;
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xfeff;
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xfdff;
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xfbff;
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xf7ff;
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xefff;
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xdfff;
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xbfff;
  v_nvm_hist_dtc_cnt = 0;
  v_nvm_hist_clr_cnt = 0;
  v_nvm_ipc_loss_cnt = 0;
  v_nvm_ipc_loss_ring = 0;
  DAT_00c29c = 0;
  DAT_00c29e = 0;
  DAT_00c2a0 = 0;
  DAT_00c2a2 = 0;
  v_nvm_low_fuel_cnt = 0;
  v_nvm_low_fuel_ring = 0;
  DAT_00c2a6 = 0;
  DAT_00c2a8 = 0;
  DAT_00c2aa = 0;
  DAT_00c2ac = 0;
  return;
}


/* ---- disassembly ----
09f49c  bclr 0xfdf2.0x4
09f49e  bclr 0xfdf2.0x5
09f4a0  bclr 0xfdf2.0x6
09f4a2  bclr 0xfdf2.0x7
09f4a4  bclr 0xfdf2.0x8
09f4a6  bclr 0xfdf2.0x9
09f4a8  bclr 0xfdf2.0xa
09f4aa  bclr 0xfdf2.0xb
09f4ac  bclr 0xfdf2.0xc
09f4ae  bclr 0xfdf2.0xd
09f4b0  bclr 0xfdf2.0xe
09f4b2  movb 0xc202,0xff1c
09f4b6  movb 0xc203,0xff1c
09f4ba  movb 0xc205,0xff1c
09f4be  mov 0xc29a,0xff1c
09f4c2  mov 0xc29c,0xff1c
09f4c6  mov 0xc29e,0xff1c
09f4ca  mov 0xc2a0,0xff1c
09f4ce  mov 0xc2a2,0xff1c
09f4d2  movb 0xc206,0xff1c
09f4d6  mov 0xc2a4,0xff1c
09f4da  mov 0xc2a6,0xff1c
09f4de  mov 0xc2a8,0xff1c
09f4e2  mov 0xc2aa,0xff1c
09f4e6  mov 0xc2ac,0xff1c
09f4ea  rets
*/
