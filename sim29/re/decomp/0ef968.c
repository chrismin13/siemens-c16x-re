// sys_trap69_rst_c1fc @ 0ef968  (40 bytes)

/* vec 0x69 TRAP 0x69: diagnostic software reset trap; logs complement-protected counter ptr 0xC1FC
   to 0xE7F4/6, WDTCON=0xFF00, SRVWDT, SRST */

void sys_trap69_rst_c1fc(void)

{
  short sVar1;
  
  v_sys_rst_reason = 0xc1fc;
  DAT_00e7f6 = 0x5e69;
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
0ef968  mov 0xfe0c,#0xc1fc
0ef96c  mov 0xe7f4,0xfe0c
0ef970  sub 0xfe0c,#0x6393
0ef974  mov 0xe7f6,0xfe0c
0ef978  mov 0xffae,#0xff00
0ef97c  srvwdt
0ef980  mov 0xfe0c,#0x1ff
0ef984  LAB_0ef984: add 0xfe0c,0xff1e
0ef988  jmpr cc_NE,0x0ef984
0ef98a  srst
0ef98e  reti
*/
