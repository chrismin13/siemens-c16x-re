// sys_timer_stop @ 096594  (24 bytes)

/* GAP (no callers found): T1/T8 run bits cleared (T01CON/T78CON high byte), T1IC=0, T8IC=0;
   counterpart of sys_timer_init */

void sys_timer_stop(void)

{
  __atomic(1);
  T01CON = T01CON & 0xb0ff;
  __atomic(1);
  T78CON = T78CON & 0xb0ff;
  T1IC = 0;
  CC2IC = 0;
  return;
}


/* ---- disassembly ----
096594  atomic #0x1
096596  bfldh 0xff50,#0x4f,#0x0
09659a  atomic #0x1
09659c  bfldh 0xff20,#0x4f,#0x0
0965a0  mov 0xff9e,#0x0
0965a4  extr #0x1
0965a6  mov 0xff7c,#0x0
0965aa  rets
*/
