// ac_torque_idx_20ms @ 09d844  (76 bytes)

/* 10 ms /2 = 20 ms (task 0x30 0d2940): computes A/C compressor load index v_ac_torque_idx (0xE01F)
   = clamp(v_ac_press_rise * 36 / v_rpm_u8, 0..255) */

void ac_torque_idx_20ms(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = v_mon_flags_fd18;
  uVar3 = v_mon_flags_fd18;
  v_mon_flags_fd18 = uVar3 & 0xfbff | ((uVar4 & 0x400) >> 10 ^ 1) << 10;
  uVar4 = v_eng_state_flags;
  if (((uVar4 & 0x100) == 0) && (uVar4 = v_mon_flags_fd18, (uVar4 & 0x400) != 0)) {
    uVar4 = v_diag_hist_flags;
    if (((uVar4 & 1) != 0) && (c_ac_tq_mode != '\0')) {
      bVar1 = v_ac_press_rise;
      bVar2 = v_rpm_u8;
      uVar4 = ((ushort)bVar1 * 0x24) / (ushort)bVar2;
      if (0xff < uVar4) {
        v_ac_torque_idx = 0xff;
        return;
      }
      v_ac_torque_idx = (char)uVar4;
      return;
    }
    v_ac_torque_idx = 0;
  }
  return;
}


/* ---- disassembly ----
09d844  bxor 0xfd18.0xa,0xfd1e.0x0
09d848  jb 0xfd30.0x8,0x09d88e
09d84c  jnb 0xfd18.0xa,0x09d88e
09d850  jnb 0xfdf2.0x0,0x09d88a
09d854  movb RL4,0x2225
09d858  cmpb RL4,#0x0
09d85a  jmpr cc_EQ,0x09d88a
09d85c  movbz r4,0xe01e
09d860  mov r12,r4
09d862  shl r12,#0x3
09d864  add r12,r4
09d866  shl r12,#0x2
09d868  movbz r4,0xe2c0
09d86c  mov 0xfe0e,r12
09d870  divu r4
09d872  mov r12,0xfe0e
09d876  cmp r12,#0xff
09d87a  jmpr cc_ULE,0x09d882
09d87c  movb 0xe01f,0xff1e
09d880  rets
09d882  LAB_09d882: mov r4,r12
09d884  movb 0xe01f,RL4
09d888  rets
09d88a  LAB_09d88a: movb 0xe01f,0xff1c
09d88e  LAB_09d88e: rets
*/
