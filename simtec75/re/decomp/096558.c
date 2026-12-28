// sys_tick_stop @ 096558  (14 bytes)

/* CC26IC off, CC26 mode 0 */

void sys_tick_stop(void)

{
  SSCRIC = SSCRIC | 0xff;
  __atomic(1);
  CCM6 = CCM6 & 0xf0ff;
  return;
}


/* ---- disassembly ----
096558  extr #0x1
09655a  bfldl 0xff74,#0x0,#0xff
09655e  atomic #0x1
096560  bfldh 0xff26,#0xf,#0x0
096564  rets
*/
