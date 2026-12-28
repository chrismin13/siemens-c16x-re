// obd_blink_task @ 0b697a  (84 bytes)

/* Task 0x35, every 250 ms (pointer 92fcc): blinks the stored codes on the engine warning lamp.
   Needs ignition on, engine stopped, brake pressed and pedal at 75 % or more (0xCB36 above 0xBF),
   and the 4 s wait 0xC812 over; an Easytronic car is left out unless FDC4.6 is clear. Letting go
   ends it until the next ignition on */

void obd_blink_task(void)

{
  if ((((((v_eng_flags & 1) == 0) || ((v_pwr_flags & 0x800) == 0)) ||
       (((v_drv_flags & 0x100) == 0 && ((v_drv_flags & 0x200) == 0)))) ||
      ((DAT_00fd76 & 0x400) != 0)) ||
     ((((v_start_gear_flags & 0x80) != 0 && ((v_start_gear_flags & 0x40) == 0)) ||
      (v_pedal_sel_raw < 0xc0)))) {
    DAT_00fd46 = DAT_00fd46 & 0xfbff;
    DAT_00f608 = 0;
  }
  else if (DAT_00c812 == '\0') {
    if (v_flt_count == '\0') {
      DAT_00fdd2 = DAT_00fdd2 & 0xfdff;
      v_odrvB_out = v_odrvB_out & 0xfdff;
      DAT_00fd46 = DAT_00fd46 & 0xf7ff;
    }
    else {
      if ((DAT_00fd46 & 0x400) != 0) {
        obd_blink_step();
        return;
      }
      obd_blink_start();
    }
    DAT_00fd46 = DAT_00fd46 | 0x400;
    return;
  }
  return;
}


/* ---- disassembly ----
0b697a  jnb 0xfdbe.0x0,0x0b69c6
0b697e  jnb 0xfd8a.0xb,0x0b69c6
0b6982  jb 0xfd40.0x8,0x0b698a
0b6986  jnb 0xfd40.0x9,0x0b69c6
0b698a  LAB_0b698a: jb 0xfd76.0xa,0x0b69c6
0b698e  jnb 0xfdc4.0x7,0x0b6996
0b6992  jnb 0xfdc4.0x6,0x0b69c6
0b6996  LAB_0b6996: movb RL1,0xcb36
0b699a  cmpb RL1,#0xbf
0b699e  jmpr cc_ULE,0x0b69c6
0b69a0  movb RL2,0xc812
0b69a4  jmpr cc_NE,0x0b69cc
0b69a6  movb RL3,0xc81a
0b69aa  jmpr cc_EQ,0x0b69bc
0b69ac  jnb 0xfd46.0xa,0x0b69b6
0b69b0  calls 0x0b69e4
0b69b4  rets
0b69b6  LAB_0b69b6: calls 0x0b6ae2
0b69ba  jmpr cc_UC,0x0b69c2
0b69bc  LAB_0b69bc: bclr 0xfdd2.0x9
0b69be  bclr 0xfdd0.0x9
0b69c0  bclr 0xfd46.0xb
0b69c2  LAB_0b69c2: bset 0xfd46.0xa
0b69c4  rets
0b69c6  LAB_0b69c6: bclr 0xfd46.0xa
0b69c8  mov 0xf608,0xff1c
0b69cc  LAB_0b69cc: rets
*/
