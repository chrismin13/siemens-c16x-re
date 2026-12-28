// io_kl15_init @ 0941e8  (22 bytes)

/* Resets the ignition-on (KL15) sensing at start-up: clears the "KL15 off" flag FD8C.0 and the
   low-sample flag FD8A.15, sets the debounce counters CD3C = 1 and CD3D = 8 and the sample sum F71C
   = 0. Because CD3C is 1 (not 10), the first low sample after boot already switches KL15 off
   (0a1b84 to 0a1bca). Called from 09796c and 097ada */

void io_kl15_init(void)

{
  v_crk_flags = v_crk_flags & 0xfffe;
  DAT_00cd3c = 1;
  v_pwr_flags = v_pwr_flags & 0x7fff;
  DAT_00cd3d = 8;
  DAT_00f71c = 0;
  return;
}


/* ---- disassembly ----
0941e8  bclr 0xfd8c.0x0
0941ea  movb RL1,#0x1
0941ec  movb 0xcd3c,RL1
0941f0  bclr 0xfd8a.0xf
0941f2  movb RL2,#0x8
0941f4  movb 0xcd3d,RL2
0941f8  mov 0xf71c,0xff1c
0941fc  rets
*/
