// catstart_window_seg @ 0d5d46  (28 bytes)

/* task 0x0A (720 deg): ends the cold-start catalyst mode 0xFDC4.0 when timer bit 0xFDC4.13 is
   clear; clears it on MAP/MAF faults */

void catstart_window_seg(void)

{
  if ((v_start_gear_flags & 1) != 0) {
    if (((v_flt_present_bits & 0x10) != 0) || ((v_flt_present_bits & 0x20) != 0)) {
      v_start_gear_flags = v_start_gear_flags & 0xcfff;
      v_tmr_catstart_lean = 0;
    }
    if ((v_start_gear_flags & 0x2000) == 0) {
      v_start_gear_flags = v_start_gear_flags & 0xfffe;
    }
  }
  return;
}


/* ---- disassembly ----
0d5d46  jnb 0xfdc4.0x0,0x0d5d60
0d5d4a  jb 0xfd9e.0x4,0x0d5d52
0d5d4e  jnb 0xfd9e.0x5,0x0d5d5a
0d5d52  LAB_0d5d52: bclr 0xfdc4.0xd
0d5d54  bclr 0xfdc4.0xc
0d5d56  mov 0xf630,0xff1c
0d5d5a  LAB_0d5d5a: jb 0xfdc4.0xd,0x0d5d60
0d5d5e  bclr 0xfdc4.0x0
0d5d60  LAB_0d5d60: rets
*/
