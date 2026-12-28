// can2_hw_offline @ 09bcc8  (18 bytes)

/* CAN2 CSR.INIT = 1 */

void can2_hw_offline(short param_1)

{
  DAT_072e00 = DAT_072e00 | 1;
  *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) = 0;
  return;
}


/* ---- disassembly ----
09bcc8  mov r13,#0xee00
09bccc  mov r14,[r13]
09bcce  bset r14.0x0
09bcd0  mov [r13],r14
09bcd2  movb RL1,#0x0
09bcd4  movb [r12+#0x2],RL1
09bcd8  rets
*/
