// sys_qovf_cnt_clr @ 0ac608  (6 bytes)

/* Clears queue overflow counter 0xC2C4=0 (called by 0b1228 on DTC clear) */

void sys_qovf_cnt_clr(void)

{
  DAT_00c2c4 = 0;
  return;
}


/* ---- disassembly ----
0ac608  mov 0xc2c4,0xff1c
0ac60c  rets
*/
