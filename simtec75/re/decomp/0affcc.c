// sys_ret0 @ 0affcc  (4 bytes)

/* CCP: checks the key for programming access: always returns 0, so it is never allowed (0a8ca8 at
   0a93e8) */

undefined2 sys_ret0(void)

{
  return 0;
}


/* ---- disassembly ----
0affcc  mov r4,#0x0
0affce  rets
*/
