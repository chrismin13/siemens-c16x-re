// imm_release_engine @ 0b1442  (16 bytes)

/* immobiliser: RELEASES the engine: clears 0xCE0C.1, state 0xCCAC = 5. Called from can_rx_488 after
   the right answer */

void imm_release_engine(void)

{
  v_sys_mode = v_sys_mode & 0xfd;
  DAT_00ccac = 5;
  return;
}


/* ---- disassembly ----
0b1442  movb RL1,#0xfd
0b1446  andb 0xce0c,RL1
0b144a  movb RL2,#0x5
0b144c  movb 0xccac,RL2
0b1450  rets
*/
