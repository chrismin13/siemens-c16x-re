// can_esp_rx_defaults @ 0b2be0  (84 bytes)

/* Values the engine ECU assumes without ABS/ESP messages: no torque request (0xD158/0xD15A/0xD172 =
   0x7FFF, 0xD15C/0xD15E = 0, 0xFD38.6 to .9 off), wheel speed 0xD160 = 0 but marked valid
   (0xFD38.10), wheel distances marked not valid (0xFD38.13/.15), their old counts 0 (0b2be0). Runs
   at boot (0aff18) and while the ABS counts as lost (0b2370) */

void can_esp_rx_defaults(void)

{
  DAT_00d168 = 0;
  DAT_00d166 = 0;
  DAT_00c7b0 = 0;
  v_esp_tq_red_slow = 0x7fff;
  v_esp_tq_red_fast = 0x7fff;
  v_esp_tq_red_min = 0x7fff;
  v_esp_tq_inc_slow = 0;
  v_esp_tq_inc_fast = 0;
  v_wheel_speed_raw = 0;
  DAT_00c7b5 = 8;
  v_can_rx_flags = v_can_rx_flags & 0xfc3f | 0xa400;
  v_drv_misc_flags = v_drv_misc_flags & 0xffe5;
  DAT_00d16a = 0;
  DAT_00d16c = 0;
  DAT_00d16e = 0;
  DAT_00d170 = 0;
  return;
}


/* ---- disassembly ----
0b2be0  bclr 0xfd38.0x6
0b2be2  bclr 0xfd38.0x7
0b2be4  bclr 0xfd38.0x8
0b2be6  bclr 0xfd38.0x9
0b2be8  mov 0xd168,0xff1c
0b2bec  mov 0xd166,0xff1c
0b2bf0  movb 0xc7b0,0xff1c
0b2bf4  mov r12,#0x7fff
0b2bf8  mov 0xd15a,r12
0b2bfc  mov 0xd158,r12
0b2c00  mov 0xd172,r12
0b2c04  mov 0xd15e,0xff1c
0b2c08  mov 0xd15c,0xff1c
0b2c0c  mov 0xd160,0xff1c
0b2c10  movb RL1,#0x8
0b2c12  movb 0xc7b5,RL1
0b2c16  bset 0xfd38.0xa
0b2c18  bclr 0xfd3a.0x1
0b2c1a  bset 0xfd38.0xf
0b2c1c  bset 0xfd38.0xd
0b2c1e  bclr 0xfd3a.0x4
0b2c20  bclr 0xfd3a.0x3
0b2c22  mov 0xd16a,0xff1c
0b2c26  mov 0xd16c,0xff1c
0b2c2a  mov 0xd16e,0xff1c
0b2c2e  mov 0xd170,0xff1c
0b2c32  rets
*/
