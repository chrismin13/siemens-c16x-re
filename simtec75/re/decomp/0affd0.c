// sys_ret1 @ 0affd0  (4 bytes)

/* CCP: asked when a tool selects a calibration page: always returns 1, allowed (0a8ca8 at 0a92de)
    */

undefined2 sys_ret1(void)

{
  return 1;
}


/* ---- disassembly ----
0affd0  mov r4,#0x1
0affd2  rets
*/
