// air_intake_switch_clear @ 0d572e  (10 bytes)

/* intake flap B off: clears FD7A.2/.5 and outputs FDCA.3/FDCC.3 */

void air_intake_switch_clear(void)

{
  DAT_00fd7a = DAT_00fd7a & 0xffdb;
  DAT_00fdcc = DAT_00fdcc & 0xfff7;
  v_odrvA_out = v_odrvA_out & 0xfff7;
  return;
}


/* ---- disassembly ----
0d572e  bclr 0xfd7a.0x5
0d5730  bclr 0xfd7a.0x2
0d5732  bclr 0xfdcc.0x3
0d5734  bclr 0xfdca.0x3
0d5736  rets
*/
