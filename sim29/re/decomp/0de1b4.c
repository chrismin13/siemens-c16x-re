// sys_evt12_tick_1ms @ 0de1b4  (56 bytes)

/* OS event 12 (0x90742): 1 ms sys_tick_isr event; if !0xFD2C.5, queues Q2 task 0x49 (0ab30c) and
   sets 0xFD2C.5 */

void sys_evt12_tick_1ms(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd2c;
  if ((uVar1 & 0x20) == 0) {
    *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x49;
    DAT_00f433 = DAT_00f433 + 1 & 0x7f;
    if (DAT_00f433 == v_sched_q2_head) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 | 0x80;
      v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
    }
    uVar1 = v_mon_flags_fd2c;
    v_mon_flags_fd2c = uVar1 | 0x20;
  }
  return;
}


/* ---- disassembly ----
0de1b4  jb 0xfd2c.0x5,0x0de1ea
0de1b8  movb RL4,#0x49
0de1bc  movbz r5,0xf433
0de1c0  movb [r5+#0xf456],RL4
0de1c4  movb RL4,0xf433
0de1c8  addb RL4,#0x1
0de1ca  andb RL4,#0x7f
0de1ce  movb 0xf433,RL4
0de1d2  cmpb RL4,0xf432
0de1d6  jmpr cc_NE,0x0de1e8
0de1d8  bset 0xfd96.0x7
0de1da  movb RL5,0xf432
0de1de  addb RL5,#0x1
0de1e0  andb RL5,#0x7f
0de1e4  movb 0xf432,RL5
0de1e8  LAB_0de1e8: bset 0xfd2c.0x5
0de1ea  LAB_0de1ea: rets
*/
