// ac_vacuum_check @ 0aeefe  (68 bytes)

/* 100 ms task 0x34: if the modelled booster pressure is above m_ac_pman_limit + c_ac_vac_ofs for
   c_ac_vac_check_delay, calls ac_vacuum_reaction (cancels catalyst heating, 0xFDC4). dormant with
   stock values: the offset 32767 can never be exceeded */

void ac_vacuum_check(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  if ((DAT_00fd2a & 0x80) == 0) {
    uVar1 = lib_map2d_u16_x8y16(0x8bac,v_rpm32,v_air_p_amb);
    uVar2 = lib_add_u16_s16_sat_u16(uVar1,c_ac_vac_ofs);
    if (uVar2 < v_booster_p) {
      if (c_ac_vac_check_delay == 0) {
        ac_vacuum_reaction();
        return;
      }
      if (DAT_00f65e == 0) {
        DAT_00f65e = (ushort)c_ac_vac_check_delay;
        return;
      }
    }
    else {
      DAT_00f65e = 0;
    }
  }
  return;
}


/* ---- disassembly ----
0aeefe  jb 0xfd2a.0x7,0x0aef40
0aef02  mov r12,#0x8bac
0aef06  movbz r13,0xcada
0aef0a  mov r14,0xd706
0aef0e  calls 0x0a3c84
0aef12  mov r12,r4
0aef14  mov r13,0x8e4
0aef18  calls 0x0a42f4
0aef1c  cmp r4,0xd10e
0aef20  jmpr cc_NC,0x0aef3c
0aef22  movb RL1,0x2dc
0aef26  jmpr cc_EQ,0x0aef36
0aef28  mov r12,0xf65e
0aef2c  jmpr cc_NE,0x0aef40
0aef2e  movbz r13,RL1
0aef30  mov 0xf65e,r13
0aef34  rets
0aef36  LAB_0aef36: calls 0x0aef42
0aef3a  rets
0aef3c  LAB_0aef3c: mov 0xf65e,0xff1c
0aef40  LAB_0aef40: rets
*/
