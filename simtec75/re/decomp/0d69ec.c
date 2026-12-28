// air_runner_out_init_a @ 0d69ec  (22 bytes)

/* flap A output to its rest state (polarity 704E5=0 -> output off) */

void air_runner_out_init_a(void)

{
  DAT_00fd7c = DAT_00fd7c & 0xffe7;
  if (c_air_flap_a_out_inv == '\0') {
    DAT_00fdd2 = DAT_00fdd2 & 0xffef;
    v_odrvB_out = v_odrvB_out & 0xffef;
    return;
  }
  DAT_00fdd2 = DAT_00fdd2 | 0x10;
  v_odrvB_out = v_odrvB_out | 0x10;
  return;
}


/* ---- disassembly ----
0d69ec  bclr 0xfd7c.0x4
0d69ee  bclr 0xfd7c.0x3
0d69f0  movb RL1,0x4e5
0d69f4  jmpr cc_EQ,0x0d69fc
0d69f6  bset 0xfdd2.0x4
0d69f8  bset 0xfdd0.0x4
0d69fa  rets
0d69fc  LAB_0d69fc: bclr 0xfdd2.0x4
0d69fe  bclr 0xfdd0.0x4
0d6a00  rets
*/
