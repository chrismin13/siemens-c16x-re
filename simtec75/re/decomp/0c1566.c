// cam_tgt_sys_init @ 0c1566  (10 bytes)

/* power-on init of cam target blend weights (0c1cdc) and park targets (0c1570) */

void cam_tgt_sys_init(void)

{
  cam_cold_blend_upd();
  cam_tgt_park_reset();
  return;
}


/* ---- disassembly ----
0c1566  calls 0x0c1cdc
0c156a  calls 0x0c1570
0c156e  rets
*/
