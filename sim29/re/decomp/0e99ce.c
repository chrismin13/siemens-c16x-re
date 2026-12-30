// sys_rstcnt_a_check_wrap @ 0e99ce  (16 bytes)

/* Wrapper calling sys_rstcnt_a_check 0e794c and returning PSW.C */

void sys_rstcnt_a_check_wrap(void)

{
  ushort uVar1;
  
  sys_rstcnt_a_check();
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0e99ce  calls 0x0e794c
0e99d2  jnb 0xff10.0x6,0x0e99da
0e99d6  bset 0xff10.0x6
0e99d8  rets
0e99da  LAB_0e99da: bclr 0xff10.0x6
0e99dc  rets
*/
