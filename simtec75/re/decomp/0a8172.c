// mon_max_tq_init @ 0a8172  (54 bytes)

/* WARNING: Removing unreachable block (ram,0x0a818e) */
/* WARNING: Removing unreachable block (ram,0x0a817a) */
/* WARNING: Removing unreachable block (ram,0x0a81a2) */
/* init for mon_max_tq_check: clears 0xE5D0, counter 0xCB94, 0xFD70.4 */

void mon_max_tq_init(void)

{
  v_tq_flags = v_tq_flags & 0xffef;
  v_mon_tq_max = 0;
  DAT_00e5d4 = 0xffff;
  v_mon_max_cnt = 0;
  DAT_00cb95 = 0xff;
  DAT_00fdfe = DAT_00fdfe | 0x200;
  return;
}


/* ---- disassembly ----
0a8172  bclr 0xfd70.0x4
0a8174  bset 0xfdfe.0x9
0a8176  jnb 0xfd70.0x4,0x0a817e
0a817a  bset 0xfd94.0x7
0a817c  bclr 0xfdfe.0xb
0a817e  LAB_0a817e: mov 0xe5d0,0xff1c
0a8182  mov 0xe5d4,0xff1e
0a8186  mov r12,0xe5d0
0a818a  cmp r12,#0x0
0a818c  jmpr cc_EQ,0x0a8192
0a818e  bset 0xfd94.0x7
0a8190  bclr 0xfdfe.0xb
0a8192  LAB_0a8192: movb 0xcb94,0xff1c
0a8196  movb 0xcb95,0xff1e
0a819a  movb RL1,0xcb94
0a819e  cmpb RL1,#0x0
0a81a0  jmpr cc_EQ,0x0a81a6
0a81a2  bset 0xfd94.0x7
0a81a4  bclr 0xfdfe.0xb
0a81a6  LAB_0a81a6: rets
*/
