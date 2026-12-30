// obd_inh_cam_diag @ 09ff36  (28 bytes)

/* Event 6 hook (0de1fa): sets cam-sensor diag inhibit 0xFD20.12 if RPM plaus (0xFD5C.4), main-relay
   (0xFD20.0/.1), Ubatt (0xFD86.3), or 0xFD2C.6 fault active */

void obd_inh_cam_diag(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd5c;
  if (((((uVar1 & 0x10) == 0) && (uVar1 = DAT_00fd20, (uVar1 & 1) == 0)) &&
      (uVar1 = DAT_00fd20, (uVar1 & 2) == 0)) &&
     ((uVar1 = v_sens_pwr_flags, (uVar1 & 8) == 0 && (uVar1 = v_mon_flags_fd2c, (uVar1 & 0x40) == 0)
      ))) {
    uVar1 = DAT_00fd20;
    DAT_00fd20 = uVar1 & 0xefff;
    return;
  }
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 | 0x1000;
  return;
}


/* ---- disassembly ----
09ff36  jb 0xfd5c.0x4,0x09ff4a
09ff3a  jb 0xfd20.0x0,0x09ff4a
09ff3e  jb 0xfd20.0x1,0x09ff4a
09ff42  jb 0xfd86.0x3,0x09ff4a
09ff46  jnb 0xfd2c.0x6,0x09ff4e
09ff4a  LAB_09ff4a: bset 0xfd20.0xc
09ff4c  rets
09ff4e  LAB_09ff4e: bclr 0xfd20.0xc
09ff50  rets
*/
