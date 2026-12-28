// sens_temp_start_latch @ 0cee62  (46 bytes)

/* called by sys_app_init: latches start ECT (0xCB57/0xCB54) and start ECT2 (0xCB5D/0xCB5B), sets
   sensor-ok bits 0xFD68 |= 0x745 */

void sens_temp_start_latch(void)

{
  v_ect_start = v_ect;
  v_ect_plaus_start = v_ect_raw;
  v_temp_flags = v_temp_flags | 0x745;
  v_ect2_start = v_ect2;
  v_ect2_plaus_start = v_ect2_raw;
  return;
}


/* ---- disassembly ----
0cee62  bset 0xfd68.0x2
0cee64  bset 0xfd68.0x0
0cee66  bset 0xfd68.0x6
0cee68  movb RL1,0xcb55
0cee6c  movb 0xcb57,RL1
0cee70  movb RL2,0xcb53
0cee74  movb 0xcb54,RL2
0cee78  bset 0xfd68.0xa
0cee7a  bset 0xfd68.0x9
0cee7c  bset 0xfd68.0x8
0cee7e  movb RL3,0xcb5c
0cee82  movb 0xcb5d,RL3
0cee86  movb RL4,0xcb5a
0cee8a  movb 0xcb5b,RL4
0cee8e  rets
*/
