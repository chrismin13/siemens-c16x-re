// sys_wdm_spi_recover @ 0e78ea  (74 bytes)

/* SSC SPI bus recovery on WDM timeout: disables SSC, pulls P3.3 CS high, waits 18 T1 ticks (48 us),
   re-inits SSCCON=0x4610, SSCTIC=0x6A, SSCRIC=0x69, re-enables SSC & kicks SSCTIC */

void sys_wdm_spi_recover(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  
  uVar1 = v_ssc_job_flags;
  v_ssc_job_flags = uVar1 & 0xffbf;
  uVar1 = v_ssc_job_flags;
  v_ssc_job_flags = uVar1 & 0xbfff;
  uVar1 = v_mon_wdm_flags;
  v_mon_wdm_flags = uVar1 & 0xfdff;
  DAT_00e3d2 = 0;
  uVar1 = SSCEIC;
  SSCEIC = uVar1 & 0xffbf;
  uVar1 = SSCCON;
  SSCCON = uVar1 & 0x7fff;
  uVar1 = P3;
  P3 = uVar1 | 8;
  sVar2 = T1;
  do {
    sVar3 = T1;
  } while ((ushort)(sVar3 - sVar2) < 0x12);
  uVar1 = P3;
  P3 = uVar1 | 0x2000;
  uVar1 = DP3;
  DP3 = uVar1 | 0x2000;
  uVar1 = P3;
  P3 = uVar1 | 0x200;
  uVar1 = DP3;
  DP3 = uVar1 | 0x200;
  uVar1 = DP3;
  DP3 = uVar1 & 0xfeff;
  __atomic(3);
  SSCCON = 0x4610;
  SSCTIC = 0x6a;
  SSCRIC = 0x69;
  uVar1 = DAT_00fd98;
  DAT_00fd98 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd98;
  DAT_00fd98 = uVar1 & 0xf7ff;
  uVar1 = SSCCON;
  SSCCON = uVar1 | 0x8000;
  uVar1 = SSCEIC;
  SSCEIC = uVar1 | 0x40;
  uVar1 = SSCTIC;
  SSCTIC = uVar1 & 0xff3f | 0xc0;
  return;
}


/* ---- disassembly ----
0e78ea  bclr 0xfdbc.0x6
0e78ec  bclr 0xfdbc.0xe
0e78ee  bclr 0xfd9a.0x9
0e78f0  movb 0xe3d2,0xff1c
0e78f4  bclr 0xff76.0x6
0e78f6  bclr 0xffb2.0xf
0e78f8  bset 0xffc4.0x3
0e78fa  mov r12,0xfe52
0e78fe  LAB_0e78fe: mov r4,0xfe52
0e7902  sub r4,r12
0e7904  cmp r4,#0x12
0e7908  jmpr cc_C,0x0e78fe
0e790a  bset 0xffc4.0xd
0e790c  bset 0xffc6.0xd
0e790e  nop
0e7910  bset 0xffc4.0x9
0e7912  bset 0xffc6.0x9
0e7914  nop
0e7916  bclr 0xffc6.0x8
0e7918  atomic #0x3
0e791a  mov 0xffb2,#0x4610
0e791e  mov 0xff72,#0x6a
0e7922  mov 0xff74,#0x69
0e7926  bclr 0xfd98.0xd
0e7928  bclr 0xfd98.0xb
0e792a  bset 0xffb2.0xf
0e792c  bset 0xff76.0x6
0e792e  bfldl 0xff72,#0xc0,#0xc0
0e7932  rets
*/
