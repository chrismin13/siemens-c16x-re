// ign_temp_corr_base @ 0aa0c6  (74 bytes)

/* raw temperature corrections from coolant x intake temp maps */

void ign_temp_corr_base(void)

{
  char cVar1;
  
  lib_axis_set_a_u8(0x3d5,0x1d,v_ect);
  lib_axis_set_b_u8(0x3de,0x1d,v_iat);
  cVar1 = lib_split2d_u8(0x2c7c,0x1d);
  v_ign_corr_cool_raw = cVar1 + -0x80;
  cVar1 = lib_split2d_u8(0x258c,0x1d);
  v_ign_corr_iat_raw = cVar1 + -0x80;
  return;
}


/* ---- disassembly ----
0aa0c6  mov r12,#0x3d5
0aa0ca  mov r13,#0x1d
0aa0ce  movbz r14,0xcb55
0aa0d2  calls 0x0a3002
0aa0d6  mov r12,#0x3de
0aa0da  mov r13,#0x1d
0aa0de  movbz r14,0xcb4f
0aa0e2  calls 0x0a3058
0aa0e6  mov r12,#0x2c7c
0aa0ea  mov r13,#0x1d
0aa0ee  calls 0x0a31d8
0aa0f2  subb RL4,#0x80
0aa0f6  movb 0xc1b6,RL4
0aa0fa  mov r12,#0x258c
0aa0fe  mov r13,#0x1d
0aa102  calls 0x0a31d8
0aa106  subb RL4,#0x80
0aa10a  movb 0xc1b7,RL4
0aa10e  rets
*/
