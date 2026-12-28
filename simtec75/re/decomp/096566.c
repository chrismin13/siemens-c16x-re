// sys_timer_init @ 096566  (46 bytes)

/* T1 and T8 stopped, both cleared, T1IC=0x74, T8IC=0x75, then both started at fcpu/128 (T1I=T8I=4,
   5.333 us/tick at 24 MHz) -> T1 = free-running timestamp, T8 = tick/PWM time base */

void sys_timer_init(void)

{
  __atomic(1);
  __atomic(1);
  T1 = 0;
  T1IC = 0x74;
  CC2IC = 0x75;
  __atomic(1);
  T01CON = T01CON & 0xb0ff | 0x4400;
  __atomic(1);
  T78CON = T78CON & 0xb0ff | 0x4400;
  return;
}


/* ---- disassembly ----
096566  atomic #0x1
096568  bfldh 0xff50,#0x4f,#0x0
09656c  atomic #0x1
09656e  bfldh 0xff20,#0x4f,#0x0
096572  mov 0xfe52,#0x0
096576  extr #0x1
096578  mov 0xfe52,#0x0
09657c  mov 0xff9e,#0x74
096580  extr #0x1
096582  mov 0xff7c,#0x75
096586  atomic #0x1
096588  bfldh 0xff50,#0x4f,#0x44
09658c  atomic #0x1
09658e  bfldh 0xff20,#0x4f,#0x44
096592  rets
*/
