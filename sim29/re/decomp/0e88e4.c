// sys_powerdown_hold @ 0e88e4  (232 bytes)

/* Main-relay drop & sticky-relay test at power-down: WDT=0xC501 (80 ms), drops 0xFDC4.8 via 0e6ab2,
   waits 40 ms (15000 ticks), if ch15 avg 0xFB50 > cal 0xF2168 waits up to 400 ms servicing WDT
   0x6D01 (200 ms) x3, latches 0xFDF8.8 if still high */

void sys_powerdown_hold(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  short sVar5;
  
  uVar2 = DAT_00fd9e;
  uVar1 = DAT_00fd92;
  DAT_00fd92 = uVar1 & 0xffdf | ((uVar2 & 4) >> 2) << 5;
  WDTCON = 0xc501;
  __service_watchdog();
  sVar4 = T1;
  do {
    uVar1 = v_ssc_job_flags;
    if ((uVar1 & 0x2000) == 0) break;
    sVar5 = T1;
  } while ((ushort)(sVar5 - sVar4) < 0x232);
  uVar1 = DAT_00fd9c;
  DAT_00fd9c = uVar1 & 0xfff7;
  uVar1 = DAT_00fd9c;
  if ((uVar1 & 4) == 0) {
    uVar1 = v_odrvA_out;
    v_odrvA_out = uVar1 & 0xfeff;
  }
  uVar3 = v_odrvA_out;
  io_odrvA_frame(uVar3);
  sVar4 = T1;
  do {
    sVar5 = T1;
  } while ((ushort)(sVar5 - sVar4) < 15000);
  uVar1 = v_adc_mrel_avg;
  if (c_mrel_sticky_thresh < uVar1) {
    WDTCON = 0x6d01;
    __service_watchdog();
    sVar4 = T1;
    while ((sVar5 = T1, (ushort)(sVar5 - sVar4) < 0x927c &&
           (uVar1 = DAT_00fd92, (uVar1 & 0x20) != 0))) {
      uVar2 = DAT_00fd9e;
      uVar1 = DAT_00fd92;
      DAT_00fd92 = uVar1 & 0xffdf | ((uVar2 & 4) >> 2) << 5;
    }
    WDTCON = 0x6d01;
    __service_watchdog();
    sVar4 = T1;
    while ((sVar5 = T1, (ushort)(sVar5 - sVar4) < 0xdbba &&
           (uVar1 = DAT_00fd92, (uVar1 & 0x20) != 0))) {
      uVar2 = DAT_00fd9e;
      uVar1 = DAT_00fd92;
      DAT_00fd92 = uVar1 & 0xffdf | ((uVar2 & 4) >> 2) << 5;
    }
    WDTCON = 0x6d01;
    __service_watchdog();
    sVar4 = T1;
    while ((sVar5 = T1, (ushort)(sVar5 - sVar4) < 0xdbba &&
           (uVar1 = DAT_00fd92, (uVar1 & 0x20) != 0))) {
      uVar2 = DAT_00fd9e;
      uVar1 = DAT_00fd92;
      DAT_00fd92 = uVar1 & 0xffdf | ((uVar2 & 4) >> 2) << 5;
    }
    uVar1 = DAT_00fd92;
    if (((uVar1 & 0x20) != 0) && (uVar1 = v_adc_mrel_avg, c_mrel_sticky_thresh < uVar1)) {
      uVar1 = DAT_00fdf8;
      DAT_00fdf8 = uVar1 | 0x100;
    }
  }
  return;
}


/* ---- disassembly ----
0e88e4  mov [-r0],r9
0e88e6  bmov 0xfd92.0x5,0xfd9e.0x2
0e88ea  mov 0xffae,#0xc501
0e88ee  srvwdt
0e88f2  mov r9,0xfe52
0e88f6  LAB_0e88f6: jnb 0xfdbc.0xd,0x0e8906
0e88fa  mov r4,0xfe52
0e88fe  sub r4,r9
0e8900  cmp r4,#0x232
0e8904  jmpr cc_C,0x0e88f6
0e8906  LAB_0e8906: bclr 0xfd9c.0x3
0e8908  jb 0xfd9c.0x2,0x0e890e
0e890c  bclr 0xfdc4.0x8
0e890e  LAB_0e890e: mov r12,0xfdc4
0e8912  calls 0x0e6ab2
0e8916  mov r9,0xfe52
0e891a  jmpa cc_UC,0x0e8920
0e891e  LAB_0e891e: nop
0e8920  LAB_0e8920: mov r4,0xfe52
0e8924  sub r4,r9
0e8926  cmp r4,#0x3a98
0e892a  jmpa cc_C,0x0e891e
0e892e  mov r4,0xfb50
0e8932  cmp r4,0x2168
0e8936  jmpa cc_ULE,0x0e89c8
0e893a  mov 0xffae,#0x6d01
0e893e  srvwdt
0e8942  mov r9,0xfe52
0e8946  jmpa cc_UC,0x0e8950
0e894a  LAB_0e894a: nop
0e894c  bmov 0xfd92.0x5,0xfd9e.0x2
0e8950  LAB_0e8950: mov r4,0xfe52
0e8954  sub r4,r9
0e8956  cmp r4,#0x927c
0e895a  jmpr cc_NC,0x0e8964
0e895c  jnb 0xfd92.0x5,0x0e8964
0e8960  jmpa cc_UC,0x0e894a
0e8964  LAB_0e8964: mov 0xffae,#0x6d01
0e8968  srvwdt
0e896c  mov r9,0xfe52
0e8970  jmpa cc_UC,0x0e897a
0e8974  LAB_0e8974: nop
0e8976  bmov 0xfd92.0x5,0xfd9e.0x2
0e897a  LAB_0e897a: mov r4,0xfe52
0e897e  sub r4,r9
0e8980  cmp r4,#0xdbba
0e8984  jmpr cc_NC,0x0e898e
0e8986  jnb 0xfd92.0x5,0x0e898e
0e898a  jmpa cc_UC,0x0e8974
0e898e  LAB_0e898e: mov 0xffae,#0x6d01
0e8992  srvwdt
0e8996  mov r9,0xfe52
0e899a  jmpa cc_UC,0x0e89a4
0e899e  LAB_0e899e: nop
0e89a0  bmov 0xfd92.0x5,0xfd9e.0x2
0e89a4  LAB_0e89a4: mov r4,0xfe52
0e89a8  sub r4,r9
0e89aa  cmp r4,#0xdbba
0e89ae  jmpr cc_NC,0x0e89b8
0e89b0  jnb 0xfd92.0x5,0x0e89b8
0e89b4  jmpa cc_UC,0x0e899e
0e89b8  LAB_0e89b8: jnb 0xfd92.0x5,0x0e89c8
0e89bc  mov r4,0xfb50
0e89c0  cmp r4,0x2168
0e89c4  jmpr cc_ULE,0x0e89c8
0e89c6  bset 0xfdf8.0x8
0e89c8  LAB_0e89c8: mov r9,[r0+]
0e89ca  rets
*/
