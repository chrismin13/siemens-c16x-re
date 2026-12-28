// sys_tick_init @ 096538  (32 bytes)

/* start 1 ms base tick: CC26 compare on T8 (mode 5), CC26 = T1+0xBB, CC26IC=0x5B (ILVL 6); first
   divider v_tick_div5=9; ISR 0xA1AC8 */

void sys_tick_init(void)

{
  SSCRIC = 0x5b;
  __atomic(1);
  CCM6 = CCM6 & 0xf0ff | 0xd00;
  CC26 = T1 + 0xbb;
  v_tick_div5 = 9;
  return;
}


/* ---- disassembly ----
096538  extr #0x1
09653a  mov 0xff74,#0x5b
09653e  atomic #0x1
096540  bfldh 0xff26,#0xf,#0xd
096544  mov r12,0xfe52
096548  add r12,#0xbb
09654c  mov 0xfe74,r12
096550  movb RL1,#0x9
096552  movb 0xced3,RL1
096556  rets
*/
