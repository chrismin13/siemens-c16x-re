// cru_fuelcut_gate_init @ 0b3e38  (8 bytes)

/* CORRECTS comment in 06_0b2.tsv: sets FD3E.1=1 (0x0002), FD3E.2=0 (0x0004), FD3E.3=0 (0x0008); old
   comment had 1-indexed bit numbers */

void cru_fuelcut_gate_init(void)

{
  v_cru_flags2 = v_cru_flags2 & 0xfff3 | 2;
  return;
}


/* ---- disassembly ----
0b3e38  bset 0xfd3e.0x1
0b3e3a  bclr 0xfd3e.0x2
0b3e3c  bclr 0xfd3e.0x3
0b3e3e  rets
*/
