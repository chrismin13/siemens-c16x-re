// can_tx_300 @ 0b0760  (66 bytes)

/* builder id 0x300 (100 ms, 8 B) = 0xC761..0xC768 */

void can_tx_300(void)

{
  v_can_tx_buf = DAT_00c761;
  DAT_00d125 = DAT_00c762;
  DAT_00d126 = DAT_00c763;
  DAT_00d127 = DAT_00c764;
  DAT_00d128 = DAT_00c765;
  DAT_00d129 = DAT_00c766;
  DAT_00d12a = DAT_00c767;
  DAT_00d12b = DAT_00c768;
  return;
}


/* ---- disassembly ----
0b0760  movb RL1,0xc761
0b0764  movb 0xd124,RL1
0b0768  movb RL2,0xc762
0b076c  movb 0xd125,RL2
0b0770  movb RL3,0xc763
0b0774  movb 0xd126,RL3
0b0778  movb RL4,0xc764
0b077c  movb 0xd127,RL4
0b0780  movb RL5,0xc765
0b0784  movb 0xd128,RL5
0b0788  movb RL1,0xc766
0b078c  movb 0xd129,RL1
0b0790  movb RL1,0xc767
0b0794  movb 0xd12a,RL1
0b0798  movb RL1,0xc768
0b079c  movb 0xd12b,RL1
0b07a0  rets
*/
