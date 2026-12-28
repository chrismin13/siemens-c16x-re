// cam_sys_start @ 0c0ab6  (14 bytes)

/* engine crank->run hook (from eng_state_machine): cam_start_init + cat-heat offset lookup 0c0e54
    */

void cam_sys_start(void)

{
  cam_start_init();
  cam_nop();
  cam_catheat_ofs_init();
  return;
}


/* ---- disassembly ----
0c0ab6  calls 0x0bc1e8
0c0aba  calls 0x0bcb28
0c0abe  calls 0x0c0e54
0c0ac2  rets
*/
