// mon_loss_tq_init @ 0a7e68  (112 bytes)

/* WARNING: Removing unreachable block (ram,0x0a7ec6) */
/* WARNING: Removing unreachable block (ram,0x0a7e9c) */
/* WARNING: Removing unreachable block (ram,0x0a7e70) */
/* WARNING: Removing unreachable block (ram,0x0a7e88) */
/* WARNING: Removing unreachable block (ram,0x0a7eb2) */
/* WARNING: Removing unreachable block (ram,0x0a7ed2) */
/* init for mon_loss_tq_check: clears 0xE5BE/E5C0/E5C4, counter 0xCB92, 0xFD70.2/.3 */

void mon_loss_tq_init(void)

{
  v_mon_tq_loss = 0;
  DAT_00e5ca = 0xffff;
  v_mon_tq_loss2 = 0;
  DAT_00e5cc = 0xffff;
  v_mon_tq_loss_f = v_tq_loss_f;
  DAT_00e5ce = ~v_tq_loss_f;
  v_mon_loss_cnt = 0;
  DAT_00cb93 = 0xff;
  v_tq_flags = v_tq_flags & 0xfff3;
  DAT_00fdfe = DAT_00fdfe | 0x180;
  return;
}


/* ---- disassembly ----
0a7e68  bclr 0xfd70.0x2
0a7e6a  bset 0xfdfe.0x7
0a7e6c  jnb 0xfd70.0x2,0x0a7e74
0a7e70  bset 0xfd94.0x7
0a7e72  bclr 0xfdfe.0xb
0a7e74  LAB_0a7e74: mov r12,0xe648
0a7e78  mov 0xe5be,0xff1c
0a7e7c  mov 0xe5ca,0xff1e
0a7e80  mov r13,0xe5be
0a7e84  cmp r13,#0x0
0a7e86  jmpr cc_EQ,0x0a7e8c
0a7e88  bset 0xfd94.0x7
0a7e8a  bclr 0xfdfe.0xb
0a7e8c  LAB_0a7e8c: mov 0xe5c0,0xff1c
0a7e90  mov 0xe5cc,0xff1e
0a7e94  mov r13,0xe5c0
0a7e98  cmp r13,#0x0
0a7e9a  jmpr cc_EQ,0x0a7ea0
0a7e9c  bset 0xfd94.0x7
0a7e9e  bclr 0xfdfe.0xb
0a7ea0  LAB_0a7ea0: mov 0xe5c4,r12
0a7ea4  mov r13,r12
0a7ea6  cpl r13
0a7ea8  mov 0xe5ce,r13
0a7eac  cmp r12,0xe5c4
0a7eb0  jmpr cc_EQ,0x0a7eb6
0a7eb2  bset 0xfd94.0x7
0a7eb4  bclr 0xfdfe.0xb
0a7eb6  LAB_0a7eb6: movb 0xcb92,0xff1c
0a7eba  movb 0xcb93,0xff1e
0a7ebe  movb RL1,0xcb92
0a7ec2  cmpb RL1,#0x0
0a7ec4  jmpr cc_EQ,0x0a7eca
0a7ec6  bset 0xfd94.0x7
0a7ec8  bclr 0xfdfe.0xb
0a7eca  LAB_0a7eca: bclr 0xfd70.0x3
0a7ecc  bset 0xfdfe.0x8
0a7ece  jnb 0xfd70.0x3,0x0a7ed6
0a7ed2  bset 0xfd94.0x7
0a7ed4  bclr 0xfdfe.0xb
0a7ed6  LAB_0a7ed6: rets
*/
