// FUN_0ef990 @ 0ef990  (40 bytes)

void FUN_0ef990(void)

{
  short sVar1;
  
  DAT_00e7f4 = 0xc1fd;
  DAT_00e7f6 = 0x5e6a;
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
0ef990  mov 0xfe0c,#0xc1fd
0ef994  mov 0xe7f4,0xfe0c
0ef998  sub 0xfe0c,#0x6393
0ef99c  mov 0xe7f6,0xfe0c
0ef9a0  mov 0xffae,#0xff00
0ef9a4  srvwdt
0ef9a8  mov 0xfe0c,#0x1ff
0ef9ac  LAB_0ef9ac: add 0xfe0c,0xff1e
0ef9b0  jmpr cc_NE,0x0ef9ac
0ef9b2  srst
0ef9b6  reti
*/
