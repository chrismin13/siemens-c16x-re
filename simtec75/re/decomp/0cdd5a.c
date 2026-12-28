// sens_pedal_init @ 0cdd5a  (86 bytes)

/* called by sys_app_init: arms pedal diag timer 0xF602 and computes pedal 1/2 full-stroke
   (0xE442/0xE444) and kickdown (0xE446/0xE448) thresholds */

void sens_pedal_init(void)

{
  short sVar1;
  
  DAT_00f602 = (ushort)c_ped_diag_period;
  sVar1 = lib_sub_sat_u16((ushort)c_ped1_max_u8 << 1,c_ped1_kd_ofs);
  v_pedal1_kd_adc = sVar1 << 1;
  sVar1 = lib_sub_sat_u16((ushort)c_ped2_max_u8 << 1,c_ped2_kd_ofs);
  v_pedal2_kd_adc = sVar1 << 1;
  v_pedal1_full_adc = lib_sub_sat_u16((ushort)c_ped1_max_u8 << 2,c_ped1_top_dead);
  v_pedal2_full_adc = lib_sub_sat_u16((ushort)c_ped2_max_u8 << 2,c_ped2_top_dead);
  return;
}


/* ---- disassembly ----
0cdd5a  movbz r12,0x33a
0cdd5e  mov 0xf602,r12
0cdd62  movbz r12,0x3f1
0cdd66  shl r12,#0x1
0cdd68  movbz r13,0x3fa
0cdd6c  calls 0x0a4eb2
0cdd70  shl r4,#0x1
0cdd72  mov 0xe446,r4
0cdd76  movbz r12,0x3f2
0cdd7a  shl r12,#0x1
0cdd7c  movbz r13,0x3fb
0cdd80  calls 0x0a4eb2
0cdd84  shl r4,#0x1
0cdd86  mov 0xe448,r4
0cdd8a  movbz r12,0x3f1
0cdd8e  shl r12,#0x2
0cdd90  movbz r13,0x3f6
0cdd94  calls 0x0a4eb2
0cdd98  mov 0xe442,r4
0cdd9c  movbz r12,0x3f2
0cdda0  shl r12,#0x2
0cdda2  movbz r13,0x3f7
0cdda6  calls 0x0a4eb2
0cddaa  mov 0xe444,r4
0cddae  rets
*/
