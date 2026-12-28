// can_tx_510 @ 0b0876  (70 bytes)

/* builder id 0x510 (500 ms) = 0xC769..0xC770 */

void can_tx_510(void)

{
  v_can_tx_buf = DAT_00c769;
  DAT_00d125 = DAT_00c76a;
  DAT_00d126 = DAT_00c76b;
  DAT_00d127 = DAT_00c76c;
  DAT_00c77c = DAT_00c76c;
  DAT_00d128 = DAT_00c76d;
  DAT_00d129 = DAT_00c76e;
  DAT_00d12a = DAT_00c76f;
  DAT_00d12b = DAT_00c770;
  return;
}


/* ---- disassembly ----
0b0876  movb RL1,0xc769
0b087a  movb 0xd124,RL1
0b087e  movb RL2,0xc76a
0b0882  movb 0xd125,RL2
0b0886  movb RL3,0xc76b
0b088a  movb 0xd126,RL3
0b088e  movb RL4,0xc76c
0b0892  movb 0xd127,RL4
0b0896  movb 0xc77c,RL4
0b089a  movb RL5,0xc76d
0b089e  movb 0xd128,RL5
0b08a2  movb RL1,0xc76e
0b08a6  movb 0xd129,RL1
0b08aa  movb RL1,0xc76f
0b08ae  movb 0xd12a,RL1
0b08b2  movb RL1,0xc770
0b08b6  movb 0xd12b,RL1
0b08ba  rets
*/
