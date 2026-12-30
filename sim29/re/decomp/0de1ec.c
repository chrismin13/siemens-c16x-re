// sys_evt05_crk_cam_err @ 0de1ec  (6 bytes)

/* OS event 5 (0x9075E): crank/cam sync/error event; directly calls 0ab12c */

void sys_evt05_crk_cam_err(void)

{
  crk_diag_evt05_teeth();
  return;
}


/* ---- disassembly ----
0de1ec  calls 0x0ab12c
0de1f0  rets
*/
