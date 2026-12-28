// imm_block_engine @ 0b1430  (18 bytes)

/* immobiliser: BLOCKS the engine: sets 0xCE0C.1, and while 0xCE0C is not 0 the crank state machine
   (crk_sync_mgr) does not let the engine run; state 0xCCAC = 6 */

void imm_block_engine(void)

{
  v_sys_mode = v_sys_mode | 2;
  DAT_00ccac = 6;
  v_can_flags = v_can_flags & 0xffdb;
  return;
}


/* ---- disassembly ----
0b1430  movb RL1,#0x2
0b1432  orb 0xce0c,RL1
0b1436  movb RL2,#0x6
0b1438  movb 0xccac,RL2
0b143c  bclr 0xfd36.0x2
0b143e  bclr 0xfd36.0x5
0b1440  rets
*/
