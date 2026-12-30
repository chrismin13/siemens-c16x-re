// at_tc_tq_boot_init @ 0d82e4  (8 bytes)

/* Boot init (0dd90c): arms 10 ms soft-timer 16 (0xF7F2 = 2 -> 20 ms) for AT torque-converter task
   0x21 */

void at_tc_tq_boot_init(void)

{
  DAT_00f7f2 = 2;
  return;
}


/* ---- disassembly ----
0d82e4  mov r4,#0x2
0d82e6  mov 0xf7f2,r4
0d82ea  rets
*/
