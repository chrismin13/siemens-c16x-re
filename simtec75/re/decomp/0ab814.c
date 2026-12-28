// evap_ctrl_init @ 0ab814  (30 bytes)

/* canister purge control init: state 0xD01E/0xD020/0xD022/0xD036 = 0, heals fault 0x32 (P0443 purge
   valve). Was misnamed cat_heat_init */

void switchD_0a0736::evap_ctrl_init(void)

{
  v_evap_state = 0;
  v_evap_substate = 0;
  DAT_00d022 = 0;
  DAT_00d036 = 0;
  obd_fault_heal(0x32);
  DAT_00fda4 = DAT_00fda4 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
  return;
}


/* ---- disassembly ----
0ab814  mov 0xd01e,0xff1c
0ab818  mov 0xd020,0xff1c
0ab81c  mov 0xd022,0xff1c
0ab820  mov 0xd036,0xff1c
0ab824  mov r12,#0x32
0ab828  calls 0x0b7548
0ab82c  bmov 0xfda4.0x2,0xfd9c.0x1
0ab830  rets
*/
