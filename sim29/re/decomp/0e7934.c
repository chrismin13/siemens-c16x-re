// sys_wdm_spi_err_check @ 0e7934  (24 bytes)

/* Validates complement pair 0xE7D9/0xE7DA (WDM SPI error bits) via 09acd8; sets PSW.C=1 if corrupt
   (S75 099b1c) */

void sys_wdm_spi_err_check(void)

{
  ushort uVar1;
  
  sys_pair8_check(0xe7d9,0xe7da);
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
0e7934  mov r12,#0xe7d9
0e7938  mov r13,#0xe7da
0e793c  calls 0x09acd8
0e7940  jnb 0xff10.0x6,0x0e7948
0e7944  bset 0xff10.0x6
0e7946  rets
0e7948  LAB_0e7948: bclr 0xff10.0x6
0e794a  rets
*/
