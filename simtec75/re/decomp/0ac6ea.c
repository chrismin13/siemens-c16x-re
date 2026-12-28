// evap_flow_clear @ 0ac6ea  (62 bytes)

/* zero evap valve/transport flow model state */

void evap_flow_clear(void)

{
  DAT_00d06e = 0;
  DAT_00d07c = 0;
  DAT_00d07a = 0;
  v_evap_purge_flow_reach = 0;
  v_evap_flow_cyl = 0;
  DAT_00d082 = 0;
  DAT_00d084 = 0;
  DAT_00d086 = 0;
  DAT_00d076 = 0;
  DAT_00d08e = 0;
  DAT_00d090 = 0;
  DAT_00d088 = 0;
  DAT_00d08a = 0;
  DAT_00d08c = 0;
  DAT_00d078 = 0;
  return;
}


/* ---- disassembly ----
0ac6ea  mov 0xd06e,0xff1c
0ac6ee  mov 0xd07c,0xff1c
0ac6f2  mov 0xd07a,0xff1c
0ac6f6  mov 0xd072,0xff1c
0ac6fa  mov 0xd074,0xff1c
0ac6fe  mov 0xd082,0xff1c
0ac702  mov 0xd084,0xff1c
0ac706  mov 0xd086,0xff1c
0ac70a  mov 0xd076,0xff1c
0ac70e  mov 0xd08e,0xff1c
0ac712  mov 0xd090,0xff1c
0ac716  mov 0xd088,0xff1c
0ac71a  mov 0xd08a,0xff1c
0ac71e  mov 0xd08c,0xff1c
0ac722  mov 0xd078,0xff1c
0ac726  rets
*/
