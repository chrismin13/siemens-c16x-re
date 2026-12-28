// FUN_0e8352 @ 0e8352  (22 bytes)

void FUN_0e8352(void)

{
  ushort uVar1;
  
  FUN_09ad56();
  uVar1 = DAT_00fd9c;
  DAT_00fd9c = uVar1 & 0xfffd;
  uVar1 = DAT_00fd9c;
  if ((uVar1 & 1) == 0) {
    uVar1 = P6;
    P6 = uVar1 & 0xffbf;
  }
  FUN_0e832e();
  __software_reset();
  return;
}


/* ---- disassembly ----
0e8352  calls 0x09ad56
0e8356  bclr 0xfd9c.0x1
0e8358  jb 0xfd9c.0x0,0x0e835e
0e835c  bclr 0xffcc.0x6
0e835e  LAB_0e835e: calls 0x0e832e
0e8362  srst
0e8366  rets
*/
