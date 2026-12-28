// misf_flt_clear_cb @ 0c6ae4  (86 bytes)

/* t_flt_path clear callback for fault ids 0x17 and 0x26..0x29: resets windows, counts, cut mask
   0xCA93, flags 0xFD58.5/.6/.7, calls fuel_cyl_disable_mask 0baece */

void misf_flt_clear_cb(void)

{
  ushort uVar1;
  
  v_misf_cat_seg_cnt = 0;
  v_misf_emiss_seg_cnt = 2;
  v_misf_map_flags = v_misf_map_flags & 0xff9f;
  v_misf_cyl_mask = 0;
  v_misf_cat_weight = 0;
  v_misf_cut_cyl_cnt = 0;
  v_misf_cyl_cut_mask = 0;
  v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
  fuel_cyl_disable_mask();
  uVar1 = 0;
  do {
    *(undefined2 *)((int3)&v_misf_emiss_cyl + (uint3)(uVar1 << 1)) = 0;
    *(undefined2 *)((int3)&v_misf_cat_cyl + (uint3)(uVar1 << 1)) = 0;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  v_misf_cat_cnt_u8 = 0;
  DAT_00ca99 = 0;
  DAT_00e114 = 0;
  DAT_00e116 = 0;
  DAT_00e102 = 0;
  v_misf_emiss_win_cnt = 0;
  v_misf_map_flags = v_misf_map_flags & 0xff7f;
  return;
}


/* ---- disassembly ----
0c6ae4  mov 0xe0fc,0xff1c
0c6ae8  mov r12,#0x2
0c6aea  mov 0xe0fe,r12
0c6aee  bclr 0xfd58.0x6
0c6af0  bclr 0xfd58.0x5
0c6af2  movb 0xcb00,0xff1c
0c6af6  movb 0xcaff,0xff1c
0c6afa  movb 0xca95,0xff1c
0c6afe  movb 0xca93,0xff1c
0c6b02  bset 0xfd44.0x7
0c6b04  calls 0x0baece
0c6b08  mov r12,#0x0
0c6b0a  LAB_0c6b0a: mov r14,#0x0
0c6b0c  mov r13,r12
0c6b0e  shl r13,#0x1
0c6b10  mov [r13+#0xe0f0],r14
0c6b14  mov [r13+#0xe0e8],r14
0c6b18  add r12,#0x1
0c6b1a  cmp r12,#0x4
0c6b1c  jmpr cc_C,0x0c6b0a
0c6b1e  movb 0xca96,0xff1c
0c6b22  movb 0xca99,0xff1c
0c6b26  mov 0xe114,0xff1c
0c6b2a  mov 0xe116,0xff1c
0c6b2e  mov 0xe102,0xff1c
0c6b32  movb 0xca9b,0xff1c
0c6b36  bclr 0xfd58.0x7
0c6b38  rets
*/
