// sys_check_stub_b @ 0e99ca  (4 bytes)

/* Stub returning PSW.C=0 (no error) */

void sys_check_stub_b(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0e99ca  bclr 0xff10.0x6
0e99cc  rets
*/
