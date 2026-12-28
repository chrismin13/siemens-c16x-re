// FUN_0ef968 @ 0ef968  (40 bytes)

void FUN_0ef968(void)

{
  short sVar1;
  
  DAT_00e7f4 = 0xc1fc;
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
