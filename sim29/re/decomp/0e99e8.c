// sys_warm_reset_init @ 0e99e8  (26 bytes)

/* Validates watchdog/reset complement pairs via 0e7934 & 0e794c; clears all via 0e7974 if corrupt,
   then calls inj_prime_enable 0e6698 */

void sys_warm_reset_init(void)

{
  ushort uVar1;
  
  sys_wdm_spi_err_check();
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    sys_rstcnt_a_check();
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) goto LAB_0e99fc;
  }
  sys_rstcnt_clear_all();
LAB_0e99fc:
  inj_prime_enable();
  return;
}


/* ---- disassembly ----
0e99e8  calls 0x0e7934
0e99ec  jb 0xff10.0x6,0x0e99f8
0e99f0  calls 0x0e794c
0e99f4  jnb 0xff10.0x6,0x0e99fc
0e99f8  LAB_0e99f8: calls 0x0e7974
0e99fc  LAB_0e99fc: calls 0x0e6698
0e9a00  rets
*/
