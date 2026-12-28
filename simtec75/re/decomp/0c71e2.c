// misf_lowload_confirm @ 0c71e2  (76 bytes)

/* called by 0c6b3a: checks low-rpm/low-load count 0xE100 >= 0x70664 and step table
   0x75088(v_cat_temp_scaled 0xE45C); in SA58300A 0x70295=0 and 0x75088=all 2 so always returns true
   on first window */

bool misf_lowload_confirm(void)

{
  char cVar1;
  
  if (c_misf_lowload_cnt_thr <= v_misf_lowload_cnt) {
    lib_axis_idx_a_u16(0x14fc,0x1c,v_cat_temp_scaled);
    cVar1 = lib_split1d_step_u8(0x1088,0x1d);
    v_misf_confirm_cnt = cVar1 + v_misf_confirm_cnt + 1;
    if (v_misf_confirm_cnt < 4) goto LAB_0c721c;
  }
  v_misf_confirm_cnt = 3;
LAB_0c721c:
  return v_misf_confirm_cnt == 3;
}


/* ---- disassembly ----
0c71e2  mov r12,0xe100
0c71e6  cmp r12,0x664
0c71ea  jmpr cc_C,0x0c7216
0c71ec  mov r12,#0x14fc
0c71f0  mov r13,#0x1c
0c71f4  mov r14,0xe45c
0c71f8  calls 0x0a3420
0c71fc  mov r12,#0x1088
0c7200  mov r13,#0x1d
0c7204  calls 0x0a3358
0c7208  addb RL4,0xca9a
0c720c  addb RL4,#0x1
0c720e  movb 0xca9a,RL4
0c7212  cmpb RL4,#0x3
0c7214  jmpr cc_ULE,0x0c721c
0c7216  LAB_0c7216: movb RL1,#0x3
0c7218  movb 0xca9a,RL1
0c721c  LAB_0c721c: movb RL1,0xca9a
0c7220  cmpb RL1,#0x3
0c7222  jmpr cc_NE,0x0c7228
0c7224  mov r12,#0x1
0c7226  jmpr cc_UC,0x0c722a
0c7228  LAB_0c7228: mov r12,#0x0
0c722a  LAB_0c722a: mov r4,r12
0c722c  rets
*/
