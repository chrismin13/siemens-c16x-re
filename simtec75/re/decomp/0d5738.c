// air_intake_switch_init @ 0d5738  (18 bytes)

/* intake flap B init at start-up and engine stop: as 0d572e, also clears last rpm CBDF and demand
   E6E2 */

void air_intake_switch_init(void)

{
  DAT_00fd7a = DAT_00fd7a & 0xffdb;
  DAT_00cbdf = 0;
  DAT_00e6e2 = 0;
  DAT_00fdcc = DAT_00fdcc & 0xfff7;
  v_odrvA_out = v_odrvA_out & 0xfff7;
  return;
}


/* ---- disassembly ----
0d5738  bclr 0xfd7a.0x5
0d573a  bclr 0xfd7a.0x2
0d573c  movb 0xcbdf,0xff1c
0d5740  mov 0xe6e2,0xff1c
0d5744  bclr 0xfdcc.0x3
0d5746  bclr 0xfdca.0x3
0d5748  rets
*/
