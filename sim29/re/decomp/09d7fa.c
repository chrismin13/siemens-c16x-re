// ac_press_delta_40ms @ 09d7fa  (74 bytes)

/* 10 ms /4 = 40 ms (task 0x30 0d2940): looks up R134a static saturation pressure v_ac_press_amb
   (0xE01D) from 910ec(v_ac_amb_temp) and computes discharge pressure rise v_ac_press_rise (0xE01E)
   = sub_sat(v_ac_press, v_ac_press_amb) */

void ac_press_delta_40ms(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  cVar1 = DAT_00e021;
  DAT_00e021 = cVar1 + '\x01';
  uVar2 = v_eng_state_flags;
  if (((uVar2 & 0x100) == 0) && (cVar1 = DAT_00e021, cVar1 == '\x04')) {
    uVar2 = v_diag_hist_flags;
    if (((uVar2 & 1) != 0) && (c_ac_tq_mode != '\0')) {
      uVar4 = v_ac_amb_temp;
      uVar3 = lib_map1d_u8_x8(0x50ec,uVar4);
      v_ac_press_amb = uVar3;
      uVar4 = v_ac_press;
      uVar4 = lib_sub_sat_u8(uVar4,uVar3);
      v_ac_press_rise = uVar4;
      DAT_00e021 = 0;
      return;
    }
    v_ac_press_amb = 0;
    DAT_00e021 = 0;
  }
  return;
}


/* ---- disassembly ----
09d7fa  subb 0xe021,0xff1e
09d7fe  jb 0xfd30.0x8,0x09d842
09d802  movb RL4,0xe021
09d806  cmpb RL4,#0x4
09d808  jmpr cc_NE,0x09d842
09d80a  jnb 0xfdf2.0x0,0x09d83a
09d80e  movb RL5,0x2225
09d812  cmpb RL5,#0x0
09d814  jmpr cc_EQ,0x09d83a
09d816  mov r12,#0x50ec
09d81a  movbz r13,0xe01c
09d81e  calls 0x0979ca
09d822  movb 0xe01d,RL4
09d826  movbz r12,0xe01b
09d82a  movbz r13,RL4
09d82c  calls 0x099064
09d830  movb 0xe01e,RL4
09d834  movb 0xe021,0xff1c
09d838  rets
09d83a  LAB_09d83a: movb 0xe01d,0xff1c
09d83e  movb 0xe021,0xff1c
09d842  LAB_09d842: rets
*/
