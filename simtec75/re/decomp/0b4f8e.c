// io_gen_lamp_check_init @ 0b4f8e  (24 bytes)

/* initializes P0621 generator lamp check counters 0xC7F0 = 0x70320 (200), 0xC7F1 = 0x702EF (80),
   0xF61E = 1 */

void io_gen_lamp_check_init(void)

{
  DAT_00c7f0 = c_gen_lamp_lo_cnt;
  DAT_00c7f1 = c_gen_lamp_hi_cnt;
  DAT_00f61e = 1;
  return;
}


/* ---- disassembly ----
0b4f8e  movb RL1,0x320
0b4f92  movb 0xc7f0,RL1
0b4f96  movb RL2,0x2ef
0b4f9a  movb 0xc7f1,RL2
0b4f9e  mov r12,#0x1
0b4fa0  mov 0xf61e,r12
0b4fa4  rets
*/
