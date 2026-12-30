// sens_ubatt_init @ 0dabd0  (18 bytes)

/* boot init (0dd90c): seeds filtered battery voltage v_ubatt_filt (0xD46E=0x89D8, 0xE384=0x89 ~
   13.7 V) */

void sens_ubatt_init(void)

{
  v_ubatt_filt_u8 = 0x89;
  v_ubatt_filt = 0x89d8;
  return;
}


/* ---- disassembly ----
0dabd0  movb RL4,#0x89
0dabd4  movb 0xe384,RL4
0dabd8  mov r4,#0x89d8
0dabdc  mov 0xd46e,r4
0dabe0  rets
*/
