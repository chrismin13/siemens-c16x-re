// odo_freeze_clear @ 0ab57c  (20 bytes)

/* NVM freeze-clear hook (0ddee4): clears triplicated CAN 0x420 rolling distance counter 0xE7A6..A8
   = 0 */

void odo_freeze_clear(void)

{
  sys_triple8_write(0xe7a6,0xe7a7,0xe7a8,0);
  return;
}


/* ---- disassembly ----
0ab57c  mov r12,#0xe7a6
0ab580  mov r13,#0xe7a7
0ab584  mov r14,#0xe7a8
0ab588  mov r15,#0x0
0ab58a  calls 0x09aab2
0ab58e  rets
*/
