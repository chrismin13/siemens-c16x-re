// sys_evt00_sw_misc @ 0de1f2  (6 bytes)

/* OS event 0 (0x90772): software event; directly calls 0ce566 */

void sys_evt00_sw_misc(void)

{
  obd_fault_summary_1s();
  return;
}


/* ---- disassembly ----
0de1f2  calls 0x0ce566
0de1f6  rets
*/
