// diag_devctl_ign_stop @ 0db492  (24 bytes)

/* Ends the spark test: CC4E = 0, timer F672 off, test mode CE0C.6 off unless the starter wait CB3E
   is still counting. Part of 'stop all' 0b908a */

void diag_devctl_ign_stop(void)

{
  DAT_00cc4e = 0;
  if (v_starter_aux_cnt == '\0') {
    v_sys_mode = v_sys_mode & 0xbf;
  }
  DAT_00f672 = 0;
  return;
}


/* ---- disassembly ----
0db492  movb 0xcc4e,0xff1c
0db496  movb RL1,0xcb3e
0db49a  jmpr cc_NE,0x0db4a4
0db49c  movb RL2,#0xbf
0db4a0  andb 0xce0c,RL2
0db4a4  LAB_0db4a4: mov 0xf672,0xff1c
0db4a8  rets
*/
