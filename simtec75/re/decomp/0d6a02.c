// air_runner_out_init_b @ 0d6a02  (22 bytes)

/* engine-stop init (from 0d97a8): intake flap A output off, polarity from 704E5; same code as
   0d69ec */

void air_runner_out_init_b(void)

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
0d6a02  bclr 0xfd7c.0x4
0d6a04  bclr 0xfd7c.0x3
0d6a06  movb RL1,0x4e5
0d6a0a  jmpr cc_EQ,0x0d6a12
0d6a0c  bset 0xfdd2.0x4
0d6a0e  bset 0xfdd0.0x4
0d6a10  rets
0d6a12  LAB_0d6a12: bclr 0xfdd2.0x4
0d6a14  bclr 0xfdd0.0x4
0d6a16  rets
*/
