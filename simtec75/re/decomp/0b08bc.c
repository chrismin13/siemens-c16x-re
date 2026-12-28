// can_tx_301 @ 0b08bc  (66 bytes)

/* builder id 0x301 (100 ms, 8 B) = 0xC771..0xC778 */

void can_tx_301(void)

{
  v_can_tx_buf = DAT_00c771;
  DAT_00d125 = DAT_00c772;
  DAT_00d126 = v_can_tx_byte_c773;
  DAT_00d127 = DAT_00c774;
  DAT_00d128 = DAT_00c775;
  DAT_00d129 = DAT_00c776;
  DAT_00d12a = DAT_00c777;
  DAT_00d12b = DAT_00c778;
  return;
}


/* ---- disassembly ----
0b08bc  movb RL1,0xc771
0b08c0  movb 0xd124,RL1
0b08c4  movb RL2,0xc772
0b08c8  movb 0xd125,RL2
0b08cc  movb RL3,0xc773
0b08d0  movb 0xd126,RL3
0b08d4  movb RL4,0xc774
0b08d8  movb 0xd127,RL4
0b08dc  movb RL5,0xc775
0b08e0  movb 0xd128,RL5
0b08e4  movb RL1,0xc776
0b08e8  movb 0xd129,RL1
0b08ec  movb RL1,0xc777
0b08f0  movb 0xd12a,RL1
0b08f4  movb RL1,0xc778
0b08f8  movb 0xd12b,RL1
0b08fc  rets
*/
