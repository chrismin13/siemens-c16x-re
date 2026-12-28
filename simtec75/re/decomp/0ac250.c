// evap_ctrl_reset @ 0ac250  (102 bytes)

/* reset evap controller state/flags/timers */

void evap_ctrl_reset(void)

{
  evap_flow_clear();
  DAT_00d056 = 0;
  v_evap_purge_ratio = 0;
  DAT_00d048 = 0;
  DAT_00d034 = 0;
  DAT_00d04e = 0;
  v_evap_air_flow_dly = 0;
  DAT_00d03e = c_evap_can_load_init;
  v_evap_can_load = c_evap_can_load_init;
  DAT_00d030 = 0;
  DAT_00d02e = 0;
  DAT_00d052 = v_air_flow_cyl;
  DAT_00d054 = v_air_flow_cyl;
  DAT_00d050 = v_air_flow_cyl;
  v_evap_purge_jump = 0;
  v_evap_flags = v_evap_flags & 0xffc0;
  DAT_00d03a = 0;
  DAT_00d038 = 0;
  DAT_00d03c = 0;
  DAT_00d022 = 0;
  DAT_00d036 = 0;
  return;
}


/* ---- disassembly ----
0ac250  calls 0x0ac6ea
0ac254  mov 0xd056,0xff1c
0ac258  mov 0xd026,0xff1c
0ac25c  mov 0xd048,0xff1c
0ac260  mov 0xd034,0xff1c
0ac264  mov 0xd04e,0xff1c
0ac268  mov 0xd032,0xff1c
0ac26c  mov r12,0x52e
0ac270  mov 0xd03e,r12
0ac274  mov 0xd02a,r12
0ac278  mov 0xd030,0xff1c
0ac27c  mov 0xd02e,0xff1c
0ac280  bclr 0xfd26.0x1
0ac282  bclr 0xfd26.0x3
0ac284  bclr 0xfd26.0x2
0ac286  bclr 0xfd26.0x5
0ac288  bclr 0xfd26.0x4
0ac28a  mov r13,0xd6e8
0ac28e  mov 0xd052,r13
0ac292  mov 0xd054,r13
0ac296  mov 0xd050,r13
0ac29a  mov 0xd024,0xff1c
0ac29e  bclr 0xfd26.0x0
0ac2a0  mov 0xd03a,0xff1c
0ac2a4  mov 0xd038,0xff1c
0ac2a8  mov 0xd03c,0xff1c
0ac2ac  mov 0xd022,0xff1c
0ac2b0  mov 0xd036,0xff1c
0ac2b4  rets
*/
