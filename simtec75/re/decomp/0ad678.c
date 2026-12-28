// diag_dpid_ring_init @ 0ad678  (12 bytes)

/* DPID frame ring indices 0xD0D0 = 0xD0D1 = 4 (empty) */

void diag_dpid_ring_init(void)

{
  DAT_00d0d1 = 4;
  DAT_00d0d0 = 4;
  return;
}


/* ---- disassembly ----
0ad678  movb RL1,#0x4
0ad67a  movb 0xd0d1,RL1
0ad67e  movb 0xd0d0,RL1
0ad682  rets
*/
