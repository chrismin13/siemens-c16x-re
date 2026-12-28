// sys_ret_cal_base @ 0affda  (6 bytes)

/* CCP: returns the start of the calibration, 0x70000 (0a8ca8 at 0a90fe) */

undefined4 sys_ret_cal_base(void)

{
  return 0x70000;
}


/* ---- disassembly ----
0affda  mov r4,#0x0
0affdc  mov r5,#0x7
0affde  rets
*/
