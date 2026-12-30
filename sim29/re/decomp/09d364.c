// ac_rpm_hi_hyst @ 09d364  (28 bytes)

/* Called by 09cc72: hysteresis on v_rpm_u8 vs c_ac_rpm_hi_on (0xF1C7B=219 -> 7008 RPM) /
   c_ac_rpm_hi_off (0xF1C76=226 -> 7232 RPM) -> 0xFD16.7 */

void ac_rpm_hi_hyst(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = v_rpm_u8;
  if (bVar1 < c_ac_rpm_hi_on) {
    uVar2 = v_ac_ctrl_flags;
    v_ac_ctrl_flags = uVar2 | 0x80;
    return;
  }
  bVar1 = v_rpm_u8;
  if (c_ac_rpm_hi_off < bVar1) {
    uVar2 = v_ac_ctrl_flags;
    v_ac_ctrl_flags = uVar2 & 0xff7f;
  }
  return;
}


/* ---- disassembly ----
09d364  movb RL4,0xe2c0
09d368  cmpb RL4,0x1c7b
09d36c  jmpr cc_NC,0x09d372
09d36e  bset 0xfd16.0x7
09d370  ret
09d372  LAB_09d372: movb RL4,0xe2c0
09d376  cmpb RL4,0x1c76
09d37a  jmpr cc_ULE,0x09d37e
09d37c  bclr 0xfd16.0x7
09d37e  LAB_09d37e: ret
*/
