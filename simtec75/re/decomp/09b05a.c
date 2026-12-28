// io_cc23_stop @ 09b05a  (16 bytes)

/* Switches the engine speed output off at shutdown (097aea): CC23 interrupt and compare off, P8.7
   high. While running, 0a1dca toggles this pin every 15 teeth, 2 pulses per crank turn */

void io_cc23_stop(void)

{
  S0RIC = 0;
  __atomic(1);
  CCM5 = CCM5 & 0xfff;
  P8 = P8 | 0x80;
  return;
}


/* ---- disassembly ----
09b05a  extr #0x1
09b05c  mov 0xff6e,#0x0
09b060  atomic #0x1
09b062  bfldh 0xff24,#0xf0,#0x0
09b066  bset 0xffd4.0x7
09b068  rets
*/
