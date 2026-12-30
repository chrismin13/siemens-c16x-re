// evap_sm_boot_init @ 0a9af8  (14 bytes)

/* Boot init (0dd90c): sets EVAP purge-off timer 0xCA28=0xFFFF and saved vapor concentration
   0xCA1E=c_evap_vapor_init 0xF18A0 */

void evap_sm_boot_init(void)

{
  v_evap_off_tmr = 0xffff;
  v_evap_vapor_saved = c_evap_vap_init;
  return;
}


/* ---- disassembly ----
0a9af8  mov 0xca28,0xff1e
0a9afc  mov r4,0x18a0
0a9b00  mov 0xca1e,r4
0a9b04  rets
*/
