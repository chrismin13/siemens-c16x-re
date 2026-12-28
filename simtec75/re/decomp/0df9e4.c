// diag_sec_boot_delay @ 0df9e4  (44 bytes)

/* Every second (task 0x4C): when F3BA is 1 it becomes 2 and the count C17E starts at 11; at 0,
   about 11 s later, F3BA = 4 and $27 may be used (0ada3e). A second wrong key sets F3BA back to 1,
   so the wait starts again (0adcf4) */

void diag_sec_boot_delay(void)

{
  if ((DAT_00f3ba & 1) != 0) {
    DAT_00f3ba = 2;
    v_sec_boot_delay = 0xb;
  }
  if ((v_sec_boot_delay != 0) && (v_sec_boot_delay = v_sec_boot_delay + -1, v_sec_boot_delay == 0))
  {
    DAT_00f3ba = 4;
  }
  return;
}


/* ---- disassembly ----
0df9e4  movb RL1,0xf3ba
0df9e8  jnb r1.0x0,0x0df9f8
0df9ec  movb RL2,#0x2
0df9ee  movb 0xf3ba,RL2
0df9f2  mov r12,#0xb
0df9f4  mov 0xc17e,r12
0df9f8  LAB_0df9f8: mov r12,0xc17e
0df9fc  jmpr cc_EQ,0x0dfa0e
0df9fe  add 0xc17e,0xff1e
0dfa02  mov r12,0xc17e
0dfa06  jmpr cc_NE,0x0dfa0e
0dfa08  movb RL1,#0x4
0dfa0a  movb 0xf3ba,RL1
0dfa0e  LAB_0dfa0e: rets
*/
