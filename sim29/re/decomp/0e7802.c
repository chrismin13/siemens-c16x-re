// sys_wdm_spi_kick @ 0e7802  (16 bytes)

/* Starts SPI WDM frame transfer: sets 0xFDBC.14 (WDM request), clears 0xFDBC.6, kicks SSCTIC if bus
   idle (0xFD98.11==0) */

void sys_wdm_spi_kick(void)

{
  ushort uVar1;
  
  uVar1 = v_ssc_job_flags;
  v_ssc_job_flags = uVar1 & 0xffbf;
  uVar1 = v_ssc_job_flags;
  v_ssc_job_flags = uVar1 | 0x4000;
  __atomic(2);
  uVar1 = DAT_00fd98;
  if ((uVar1 & 0x800) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 & 0xff3f | 0xc0;
  }
  return;
}


/* ---- disassembly ----
0e7802  bclr 0xfdbc.0x6
0e7804  bset 0xfdbc.0xe
0e7806  atomic #0x2
0e7808  jb 0xfd98.0xb,0x0e7810
0e780c  bfldl 0xff72,#0xc0,#0xc0
0e7810  LAB_0e7810: rets
*/
