// lam_adapt_reset @ 0da580  (48 bytes)

/* [unused] Would clear all learned mixture corrections (0xF470 to 0xF47A, 0xCB4A, 0xF4AA, 0xF4B2,
   0xF4B4, FD80.9) and the catalyst age 0xF5CC. Nothing calls it: its address is in no call, jump or
   pointer table of the whole image. Learned values are really reset by the load routines (0dd670)
   through the reset bits in 0xE778 */

void lam_adapt_reset(void)

{
  v_lam_ltft_add = 0;
  v_lam_ltft_mul = 0;
  v_lam_ltft_cell0 = 0;
  v_lam_ltft_cell1 = 0;
  v_lam_ltft_cell2 = 0;
  v_lam_ltft_cell3 = 0;
  v_cat_coldstart_cnt = 0;
  v_eng_fc_flags = v_eng_fc_flags & 0xfdff;
  v_cat_age_metric = 0;
  DAT_00f4aa = 0;
  DAT_00f4b2 = 0;
  v_lam_dly_trim_i = 0;
  return;
}


/* ---- disassembly ----
0da580  mov 0xf47a,0xff1c
0da584  mov 0xf470,0xff1c
0da588  mov 0xf472,0xff1c
0da58c  mov 0xf474,0xff1c
0da590  mov 0xf476,0xff1c
0da594  mov 0xf478,0xff1c
0da598  movb 0xcb4a,0xff1c
0da59c  bclr 0xfd80.0x9
0da59e  movb 0xf5cc,0xff1c
0da5a2  mov 0xf4aa,0xff1c
0da5a6  mov 0xf4b2,0xff1c
0da5aa  mov 0xf4b4,0xff1c
0da5ae  rets
*/
