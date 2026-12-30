// evap_delay_buf_boot_init @ 0a9456  (10 bytes)

/* Boot init (0dd90c): initializes EVAP 25-entry transport-delay ring-buffer pointer 0xC9D8 = 0xC9A6
    */

void evap_delay_buf_boot_init(void)

{
  v_evap_delay_ptr = 0xc9a6;
  return;
}


/* ---- disassembly ----
0a9456  mov r4,#0xc9a6
0a945a  mov 0xc9d8,r4
0a945e  rets
*/
