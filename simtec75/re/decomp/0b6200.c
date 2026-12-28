// cool_fan_faults_heal @ 0b6200  (58 bytes)

/* heals fan relay faults 0x2C-0x2F (P0480-P0483) */

void cool_fan_faults_heal(void)

{
  DAT_00fd46 = DAT_00fd46 & 0xff8f;
  obd_fault_heal(0x2c);
  DAT_00fda2 = DAT_00fda2 & 0xefff | ((v_flt_status_tmp & 2) >> 1) << 0xc;
  obd_fault_heal(0x2d);
  DAT_00fda2 = DAT_00fda2 & 0xdfff | ((v_flt_status_tmp & 2) >> 1) << 0xd;
  obd_fault_heal(0x2e);
  DAT_00fda2 = DAT_00fda2 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
  DAT_00fd46 = DAT_00fd46 & 0xff7f;
  obd_fault_heal(0x2f);
  DAT_00fda2 = DAT_00fda2 & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
  return;
}


/* ---- disassembly ----
0b6200  bclr 0xfd46.0x6
0b6202  bclr 0xfd46.0x5
0b6204  bclr 0xfd46.0x4
0b6206  mov r12,#0x2c
0b620a  calls 0x0b7548
0b620e  bmov 0xfda2.0xc,0xfd9c.0x1
0b6212  mov r12,#0x2d
0b6216  calls 0x0b7548
0b621a  bmov 0xfda2.0xd,0xfd9c.0x1
0b621e  mov r12,#0x2e
0b6222  calls 0x0b7548
0b6226  bmov 0xfda2.0xe,0xfd9c.0x1
0b622a  bclr 0xfd46.0x7
0b622c  mov r12,#0x2f
0b6230  calls 0x0b7548
0b6234  bmov 0xfda2.0xf,0xfd9c.0x1
0b6238  rets
*/
