// diag_runtime_min_clear @ 09f4ec  (30 bytes)

/* Helper (09f358): zeroes dual-redundant 32-bit ECU runtime minute counter 0xE76E:0xE770 and
   mirrors 0xE772:0xE774 via 09aa76 */

void diag_runtime_min_clear(void)

{
  sys_pair16_write(0xe770,0xe774,0);
  sys_pair16_write(0xe76e,0xe772,0);
  return;
}


/* ---- disassembly ----
09f4ec  mov r12,#0xe770
09f4f0  mov r13,#0xe774
09f4f4  mov r14,#0x0
09f4f6  calls 0x09aa76
09f4fa  mov r12,#0xe76e
09f4fe  mov r13,#0xe772
09f502  mov r14,#0x0
09f504  calls 0x09aa76
09f508  rets
*/
