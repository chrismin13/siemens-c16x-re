// ac_press_sensor_100ms @ 09d750  (128 bytes)

/* 100 ms (task 0x27 0d29d4): reads A/C pressure sensor v_adc_mux[7] (0xF922->0xC8E8), range-checks
   [0xF17C0..0xF17BC], linearises via 910e4 with 1-sample spike filter (>0xF17B7) -> v_ac_press
   (0xE01B) */

void ac_press_sensor_100ms(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  
  uVar1 = v_adc_ac_press;
  v_ac_press_adc = uVar1 & 0x3ff;
  uVar1 = v_diag_hist_flags;
  if (((uVar1 & 1) == 0) || (c_ac_tq_mode == '\0')) {
    v_ac_press = 0;
  }
  else {
    uVar1 = v_ac_press_adc;
    if ((c_ac_press_adc_min < uVar1) && (uVar1 < c_ac_press_adc_max)) {
      uVar3 = lib_map1d_u8_x16(0x50e4,uVar1);
      uVar2 = v_ac_press;
      bVar4 = lib_absdiff_u8(uVar2,uVar3);
      if (DAT_0f17b7 < bVar4) {
        uVar1 = v_mon_flags_fd18;
        if ((uVar1 & 0x200) == 0) {
          uVar1 = v_mon_flags_fd18;
          v_mon_flags_fd18 = uVar1 | 0x200;
          uVar2 = DAT_00e020;
          v_ac_press = uVar2;
        }
        else {
          uVar1 = v_mon_flags_fd18;
          v_mon_flags_fd18 = uVar1 & 0xfdff;
          v_ac_press = uVar3;
        }
      }
      else {
        uVar1 = v_mon_flags_fd18;
        v_mon_flags_fd18 = uVar1 & 0xfdff;
        v_ac_press = uVar3;
      }
    }
    else {
      v_ac_press = DAT_0f17c2;
    }
  }
  uVar2 = v_ac_press;
  DAT_00e020 = uVar2;
  return;
}


/* ---- disassembly ----
09d750  mov [-r0],r6
09d752  mov r4,0xf922
09d756  and r4,#0x3ff
09d75a  mov 0xc8e8,r4
09d75e  jnb 0xfdf2.0x0,0x09d7c0
09d762  movb RL4,0x2225
09d766  cmpb RL4,#0x0
09d768  jmpr cc_EQ,0x09d7c0
09d76a  mov r4,0xc8e8
09d76e  cmp r4,0x17c0
09d772  jmpr cc_ULE,0x09d7b6
09d774  cmp r4,0x17bc
09d778  jmpr cc_NC,0x09d7b6
09d77a  mov r12,#0x50e4
09d77e  mov r13,r4
09d780  calls 0x098116
09d784  movb RL6,RL4
09d786  movbz r12,0xe01b
09d78a  movbz r13,RL6
09d78c  calls 0x0990e2
09d790  cmpb RL4,0x17b7
09d794  jmpr cc_ULE,0x09d7ae
09d796  jnb 0xfd18.0x9,0x09d7a2
09d79a  bclr 0xfd18.0x9
09d79c  movb 0xe01b,RL6
09d7a0  jmpr cc_UC,0x09d7c4
09d7a2  LAB_09d7a2: bset 0xfd18.0x9
09d7a4  movb RL4,0xe020
09d7a8  movb 0xe01b,RL4
09d7ac  jmpr cc_UC,0x09d7c4
09d7ae  LAB_09d7ae: bclr 0xfd18.0x9
09d7b0  movb 0xe01b,RL6
09d7b4  jmpr cc_UC,0x09d7c4
09d7b6  LAB_09d7b6: movb RL4,0x17c2
09d7ba  movb 0xe01b,RL4
09d7be  jmpr cc_UC,0x09d7c4
09d7c0  LAB_09d7c0: movb 0xe01b,0xff1c
09d7c4  LAB_09d7c4: movb RL4,0xe01b
09d7c8  movb 0xe020,RL4
09d7cc  mov r6,[r0+]
09d7ce  rets
*/
