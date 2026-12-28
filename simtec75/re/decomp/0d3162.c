// tq_tcu_init_b @ 0d3162  (44 bytes)

/* Takes back all gearbox torque requests at engine stop (0d9814): limits 0xE634/0xE636 = 0x7FFF,
   0xE638, 0xE63A, 0xE63C, 0xE640, 0xE642, 0xE644 and 0xCBB1 = 0, 0xFD72.14 clear. Same code as
   0d3136 */

void tq_tcu_init_b(void)

{
  DAT_00cbb1 = 0;
  v_tcu_tq_max_slow = 0x7fff;
  v_tcu_tq_max_fast = 0x7fff;
  v_tcu_tq_min_slow = 0;
  v_tcu_tq_min_fast = 0;
  DAT_00e63c = 0;
  DAT_00e640 = 0;
  DAT_00e642 = 0;
  DAT_00e644 = 0;
  v_tq_interv_flags = v_tq_interv_flags & 0xbfff;
  return;
}


/* ---- disassembly ----
0d3162  movb 0xcbb1,0xff1c
0d3166  mov r12,#0x7fff
0d316a  mov 0xe636,r12
0d316e  mov 0xe634,r12
0d3172  mov 0xe63a,0xff1c
0d3176  mov 0xe638,0xff1c
0d317a  mov 0xe63c,0xff1c
0d317e  mov 0xe640,0xff1c
0d3182  mov 0xe642,0xff1c
0d3186  mov 0xe644,0xff1c
0d318a  bclr 0xfd72.0xe
0d318c  rets
*/
