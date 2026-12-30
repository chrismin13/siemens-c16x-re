// ac_rpm_lo_hyst @ 09d380  (54 bytes)

/* Called by 09cc72: hysteresis on v_rpm_u8 vs c_ac_rpm_lo_on (0xF1C78=27 -> 864 RPM, or 0xF1C77) /
   c_ac_rpm_lo_off (0xF1C7C=15 -> 480 RPM) -> 0xFD16.11 */

void ac_rpm_lo_hyst(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = v_rpm_u8;
  if ((((bVar1 <= c_ac_rpm_lo_on) || (uVar2 = v_mon_flags_fd2c, (uVar2 & 0x2000) != 0)) ||
      (uVar2 = DAT_00fd78, (uVar2 & 0x800) != 0)) &&
     ((bVar1 = v_rpm_u8, bVar1 <= DAT_0f1c77 ||
      ((uVar2 = v_mon_flags_fd2c, (uVar2 & 0x2000) == 0 &&
       (uVar2 = DAT_00fd78, (uVar2 & 0x800) == 0)))))) {
    bVar1 = v_rpm_u8;
    if (bVar1 < c_ac_rpm_lo_off) {
      uVar2 = v_ac_ctrl_flags;
      v_ac_ctrl_flags = uVar2 & 0xf7ff;
    }
    return;
  }
  uVar2 = v_ac_ctrl_flags;
  v_ac_ctrl_flags = uVar2 | 0x800;
  return;
}


/* ---- disassembly ----
09d380  movb RL4,0xe2c0
09d384  cmpb RL4,0x1c78
09d388  jmpr cc_ULE,0x09d392
09d38a  jb 0xfd2c.0xd,0x09d392
09d38e  jnb 0xfd78.0xb,0x09d3a4
09d392  LAB_09d392: movb RL4,0xe2c0
09d396  cmpb RL4,0x1c77
09d39a  jmpr cc_ULE,0x09d3a8
09d39c  jb 0xfd2c.0xd,0x09d3a4
09d3a0  jnb 0xfd78.0xb,0x09d3a8
09d3a4  LAB_09d3a4: bset 0xfd16.0xb
09d3a6  ret
09d3a8  LAB_09d3a8: movb RL4,0xe2c0
09d3ac  cmpb RL4,0x1c7c
09d3b0  jmpr cc_NC,0x09d3b4
09d3b2  bclr 0xfd16.0xb
09d3b4  LAB_09d3b4: ret
*/
