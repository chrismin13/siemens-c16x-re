// cam_sys_start @ 0bd074  (14 bytes)

/* Master VVT crank->run hook (0dde06): calls 0b83ac, cam_start_nop (0b9872), cam_catheat_ofs_init
   (0bd404; S75 twin 0c0ab6) */

void cam_sys_start(void)

{
  cam_start_init();
  cam_start_nop();
  cam_catheat_ofs_init();
  return;
}


/* ---- disassembly ----
0bd074  calls 0x0b83ac
0bd078  calls 0x0b9872
0bd07c  calls 0x0bd404
0bd080  rets
*/
