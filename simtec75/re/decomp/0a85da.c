// mon_perm_tq_init @ 0a85da  (90 bytes)

/* WARNING: Removing unreachable block (ram,0x0a861a) */
/* WARNING: Removing unreachable block (ram,0x0a85ea) */
/* WARNING: Removing unreachable block (ram,0x0a85fe) */
/* WARNING: Removing unreachable block (ram,0x0a862e) */
/* init for mon_perm_tq: clears 0xE5F0, 0xCB9C/CB9D, reloads hold counter 0xCB9E = 0x73A45 (7) */

void mon_perm_tq_init(void)

{
  v_mon_tq_permitted = 0;
  DAT_00e5f2 = 0xffff;
  v_mon_perm_tq_b = 0;
  DAT_00cba0 = 0xff;
  v_mon_perm_hold = c_mon_perm_hold;
  DAT_00cb9f = ~c_mon_perm_hold;
  v_mon_demand = 0;
  DAT_00cba1 = 0xff;
  return;
}


/* ---- disassembly ----
0a85da  mov 0xe5f0,0xff1c
0a85de  mov 0xe5f2,0xff1e
0a85e2  mov r12,0xe5f0
0a85e6  cmp r12,#0x0
0a85e8  jmpr cc_EQ,0x0a85ee
0a85ea  bset 0xfd94.0x7
0a85ec  bclr 0xfdfe.0xb
0a85ee  LAB_0a85ee: movb 0xcb9d,0xff1c
0a85f2  movb 0xcba0,0xff1e
0a85f6  movb RL1,0xcb9d
0a85fa  cmpb RL1,#0x0
0a85fc  jmpr cc_EQ,0x0a8602
0a85fe  bset 0xfd94.0x7
0a8600  bclr 0xfdfe.0xb
0a8602  LAB_0a8602: movb RL1,0x3a45
0a8606  movb 0xcb9e,RL1
0a860a  cplb RL1
0a860c  movb 0xcb9f,RL1
0a8610  movb RL2,0xcb9e
0a8614  cmpb RL2,0x3a45
0a8618  jmpr cc_EQ,0x0a861e
0a861a  caseD_5b: bset 0xfd94.0x7
0a861c  bclr 0xfdfe.0xb
0a861e  LAB_0a861e: movb 0xcb9c,0xff1c
0a8622  movb 0xcba1,0xff1e
0a8626  movb RL1,0xcb9c
0a862a  cmpb RL1,#0x0
0a862c  jmpr cc_EQ,0x0a8632
0a862e  bset 0xfd94.0x7
0a8630  bclr 0xfdfe.0xb
0a8632  LAB_0a8632: rets
*/
