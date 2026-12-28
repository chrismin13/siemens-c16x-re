// obd_blink_init @ 0b6924  (28 bytes)

/* blink-code output init: 0xC812=40, 0xC819=cal 0x70341 (0), 0xF608=25 */

void obd_blink_init(void)

{
  DAT_00fd46 = DAT_00fd46 & 0xfbff;
  DAT_00c812 = 0x28;
  DAT_00c819 = c_obd_blink_init_cfg;
  DAT_00f608 = 0x19;
  return;
}


/* ---- disassembly ----
0b6924  bclr 0xfd46.0xa
0b6926  movb RL1,#0x28
0b692a  movb 0xc812,RL1
0b692e  movb RL2,0x341
0b6932  movb 0xc819,RL2
0b6936  mov r12,#0x19
0b693a  mov 0xf608,r12
0b693e  rets
*/
