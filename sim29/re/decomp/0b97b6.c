// cam_park_nvm_reset @ 0b97b6  (26 bytes)

/* Resets persistent intake/exhaust learned park angles (0xC31E/0xC322) to cal park
   (0xF1864/0xF1863) and offsets (0xC320/0xC324) to 0 */

void cam_park_nvm_reset(void)

{
  v_cam_in_park_nvm = (ushort)c_cam_in_park;
  v_cam_in_park_ofs_nvm = 0;
  v_cam_ex_park_nvm = (ushort)c_cam_ex_park;
  v_cam_ex_park_ofs_nvm = 0;
  return;
}


/* ---- disassembly ----
0b97b6  movbz r4,0x1864
0b97ba  mov 0xc31e,r4
0b97be  mov 0xc320,0xff1c
0b97c2  movbz r4,0x1863
0b97c6  mov 0xc322,r4
0b97ca  mov 0xc324,0xff1c
0b97ce  rets
*/
