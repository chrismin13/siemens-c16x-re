// fuel_soak_time_boot_init @ 0d15cc  (6 bytes)

/* Boot init (0dd90c): sets latched soak time 0xD24C = 0xFFFF */

void fuel_soak_time_boot_init(void)

{
  v_eng_soak_time = 0xffff;
  return;
}


/* ---- disassembly ----
0d15cc  mov 0xd24c,0xff1e
0d15d0  rets
*/
