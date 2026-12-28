// ac_switch_delay_tick @ 0aef8c  (18 bytes)

/* 100 ms task 0x50: counts 0xC745 down after a relay change and sets 0xFD2A.6 at 0, which only goes
   into a CAN status bit (0b0530). Loaded only with an Easytronic gearbox, so dormant here */

void ac_switch_delay_tick(void)

{
  if (DAT_00c745 == '\0') {
    DAT_00fd2a = DAT_00fd2a | 0x40;
    return;
  }
  DAT_00c745 = DAT_00c745 + -1;
  DAT_00fd2a = DAT_00fd2a & 0xffbf;
  return;
}


/* ---- disassembly ----
0aef8c  movb RL1,0xc745
0aef90  jmpr cc_EQ,0x0aef9a
0aef92  addb 0xc745,0xff1e
0aef96  bclr 0xfd2a.0x6
0aef98  rets
0aef9a  LAB_0aef9a: bset 0xfd2a.0x6
0aef9c  rets
*/
