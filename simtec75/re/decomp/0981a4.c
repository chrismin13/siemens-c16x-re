// can_api_init @ 0981a4  (14 bytes)

/* Boot: marks the three layers of the CAN1 software as off: message layer 0xF908, ISO-TP layer
   0xF888 and controller driver 0xF806 all = 0 (0981a4). They only start with code 0x13 of
   can_api_request. Called once, by sys_main 097992 */

void can_api_init(void)

{
  DAT_00f908 = 0;
  v_isotp_open = 0;
  DAT_00f806 = 0;
  return;
}


/* ---- disassembly ----
0981a4  mov 0xf908,0xff1c
0981a8  mov 0xf888,0xff1c
0981ac  mov 0xf806,0xff1c
0981b0  rets
*/
