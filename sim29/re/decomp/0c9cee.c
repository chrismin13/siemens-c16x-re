// misf_kl15_init @ 0c9cee  (6 bytes)

/* KL15-on (0ddb62): calls misf_qual_reset (0cb612) */

void misf_kl15_init(void)

{
  misf_qual_reset();
  return;
}


/* ---- disassembly ----
0c9cee  calls 0x0cb612
0c9cf2  rets
*/
