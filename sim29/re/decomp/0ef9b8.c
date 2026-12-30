// sys_trap68_rst_c1ff @ 0ef9b8  (40 bytes)

/* vec 0x68 TRAP 0x68: diagnostic software reset trap; logs complement-protected counter ptr 0xC1FF
   to 0xE7F4/6, WDTCON=0xFF00, SRVWDT, SRST */

void sys_trap68_rst_c1ff(void)

{
  short sVar1;
  
  v_sys_rst_reason = 0xc1ff;
  DAT_00e7f6 = 0x5e6c;
  WDTCON = 0xff00;
  __service_watchdog();
  sVar1 = 0x1ff;
  do {
    sVar1 = sVar1 + -1;
  } while (sVar1 != 0);
  __software_reset();
  return;
}


/* ---- disassembly ----
0ef9b8  mov 0xfe0c,#0xc1ff
0ef9bc  mov 0xe7f4,0xfe0c
0ef9c0  sub 0xfe0c,#0x6393
0ef9c4  mov 0xe7f6,0xfe0c
0ef9c8  mov 0xffae,#0xff00
0ef9cc  srvwdt
0ef9d0  mov 0xfe0c,#0x1ff
0ef9d4  LAB_0ef9d4: add 0xfe0c,0xff1e
0ef9d8  jmpr cc_NE,0x0ef9d4
0ef9da  srst
0ef9de  reti
*/
