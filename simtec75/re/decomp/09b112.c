// knk_spi_init @ 09b112  (38 bytes)

/* Start of the knock chip: puts the frame 0x46 0x00 0x00 0x00 0x00 into 0xCD78 to 0xCD7C, clears
   the two error-filter bits FD96.0 and .1 and asks for the frame to be sent (FDEA.15 and the T6
   interrupt). 0x46 is the set-up command of the TPIC8101/HIP9011 command set (8 MHz clock, data
   output on); the four zeros select filter step 0 and leave the other settings at their command
   defaults */

void knk_spi_init(void)

{
  v_sys_flags = v_sys_flags & 0xfffc;
  v_knk_spi_frame = 0x46;
  DAT_00cd79 = 0;
  DAT_00cd7a = 0;
  DAT_00cd7b = 0;
  DAT_00cd7c = 0;
  v_spi_req = v_spi_req | 0x8000;
  T6IC = T6IC & 0xff7f | 0x80;
  return;
}


/* ---- disassembly ----
09b112  bclr 0xfd96.0x0
09b114  bclr 0xfd96.0x1
09b116  movb RL1,#0x46
09b11a  movb 0xcd78,RL1
09b11e  movb 0xcd79,0xff1c
09b122  movb 0xcd7a,0xff1c
09b126  movb 0xcd7b,0xff1c
09b12a  movb 0xcd7c,0xff1c
09b12e  bset 0xfdea.0xf
09b130  extr #0x1
09b132  bfldl 0xff68,#0x80,#0x80
09b136  rets
*/
