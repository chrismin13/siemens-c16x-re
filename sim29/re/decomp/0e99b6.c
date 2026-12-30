// sys_check_stub_a @ 0e99b6  (4 bytes)

/* Stub returning PSW.C=0 (no error); called during startup/warm-reset checks */

void sys_check_stub_a(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0e99b6  bclr 0xff10.0x6
0e99b8  rets
*/
