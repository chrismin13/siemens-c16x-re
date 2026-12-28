// sys_set_e6da_10 @ 0d5444  (8 bytes)

/* Start-up (from 0dcd76): sets the after-run time 0xE6DA to 10 s until the real value is calculated
    */

void sys_set_e6da_10(void)

{
  v_afterrun_s = 10;
  return;
}


/* ---- disassembly ----
0d5444  mov r12,#0xa
0d5446  mov 0xe6da,r12
0d544a  rets
*/
