// tq_eff_prod_boot_init @ 09cb4a  (10 bytes)

/* Boot init (0dd90c): initializes torque efficiency product v_tq_eff_prod (0xC8D0) = 0x8000 (1.0)
    */

void tq_eff_prod_boot_init(void)

{
  v_tq_eff_prod = 0x8000;
  return;
}


/* ---- disassembly ----
09cb4a  mov r4,#0x8000
09cb4e  mov 0xc8d0,r4
09cb52  rets
*/
