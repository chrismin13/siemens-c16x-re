// tq_drag_reached @ 0d108a  (390 bytes)

/* FD6E.13 latch, mode cal 0x70244 = 3: ONE set path (0xE578 <= 0xE550 and 0xE55C <= 0xE552); clear
   needs 0xE578 > 0xE550 + 1.5 Nm and air setpoint 0xE50A + cal 0x70640 >= predicted charge 0xD6DE
    */

void tq_drag_reached(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  
  lib_axis_set_b_u8(0x309,0x1d,v_ect);
  lib_axis_set_a_u8(0x2fc,0x1d,v_rpm32);
  uVar1 = lib_split2d_u16(0x218c,0x1f);
  lib_axis_set_b_u16(0x814,0x1d,v_ac_torque + -0x8000);
  uVar2 = lib_split2d_u16(0x21ec,0x1f);
  v_tq_min_ind_raw = lib_add_sat_s16(uVar1,uVar2);
  sVar3 = v_tq_min_ind_raw;
  if ((v_eng_flags & 0x20) != 0) {
    sVar3 = lib_split1d_u16(0x214c,0x1f);
    v_tq_min_fc_add = sVar3 + -0x8000;
    sVar3 = lib_add_sat_s16(v_tq_min_ind_raw,v_tq_min_fc_add);
    if (sVar3 < 1) {
      sVar3 = 0;
    }
  }
  v_tq_min_ind = sVar3;
  DAT_00cb8c = c_drag_reached_mode;
  if (c_drag_reached_mode == '\0') {
    v_tq_min_ign = lib_mul_s16_u16_shr15_sat(DAT_00e560,v_ign_eff_retlim);
    if (v_tq_min_ign <= v_tq_req_spark) {
      sVar3 = lib_add_sat_s16(v_tq_min_ign,c_drag_reached_hyst);
      if (v_tq_req_spark <= sVar3) goto LAB_0d120a;
LAB_0d1208:
      v_tq_flags2 = v_tq_flags2 & 0xdfff;
      goto LAB_0d120a;
    }
  }
  else {
    if (c_drag_reached_mode != '\x01') {
      if (c_drag_reached_mode == '\x02') {
        tq_min_air_calc();
        if (v_tq_min_air < v_tq_act_base) {
          sVar3 = lib_add_sat_s16(v_tq_min_air,c_drag_reached_hyst);
          if (v_tq_act_base <= sVar3) goto LAB_0d1202;
LAB_0d1200:
          v_tq_flags2 = v_tq_flags2 & 0xdfff;
          goto LAB_0d1202;
        }
      }
      else {
        if (c_drag_reached_mode != '\x03') goto LAB_0d1208;
        tq_min_ign_calc();
        tq_min_air_calc();
        if ((v_tq_min_ign < v_tq_req_fast) || (v_tq_min_air < v_tq_act_base)) {
          sVar3 = lib_add_sat_s16(v_tq_min_ign,c_drag_reached_hyst);
          if ((v_tq_req_fast <= sVar3) ||
             (uVar4 = lib_add_sat_u16(v_air_charge_sp,c_drag_air_margin), uVar4 < v_air_charge_pred)
             ) goto LAB_0d1202;
          goto LAB_0d1200;
        }
      }
      v_tq_flags2 = v_tq_flags2 | 0x2000;
LAB_0d1202:
      tq_near_min_flag();
      return;
    }
    tq_min_ign_calc();
    if (v_tq_min_ign < v_tq_req_fast) {
      sVar3 = lib_add_sat_s16(v_tq_min_ign,c_drag_reached_hyst);
      if (v_tq_req_fast <= sVar3) goto LAB_0d120a;
      goto LAB_0d1208;
    }
  }
  v_tq_flags2 = v_tq_flags2 | 0x2000;
LAB_0d120a:
  v_tq_flags2 = v_tq_flags2 & 0xbfff;
  return;
}


/* ---- disassembly ----
0d108a  mov [-r0],r8
0d108c  mov r12,#0x309
0d1090  mov r13,#0x1d
0d1094  movbz r14,0xcb55
0d1098  calls 0x0a3058
0d109c  mov r12,#0x2fc
0d10a0  mov r13,#0x1d
0d10a4  movbz r14,0xcada
0d10a8  calls 0x0a3002
0d10ac  mov r12,#0x218c
0d10b0  mov r13,#0x1f
0d10b4  calls 0x0a3296
0d10b8  mov r8,r4
0d10ba  mov r12,#0x814
0d10be  mov r13,#0x1d
0d10c2  mov r14,0xe5f6
0d10c6  add r14,#0x8000
0d10ca  calls 0x0a310a
0d10ce  mov r12,#0x21ec
0d10d2  mov r13,#0x1f
0d10d6  calls 0x0a3296
0d10da  mov r13,r4
0d10dc  mov r12,r8
0d10de  calls 0x0a4270
0d10e2  mov 0xe556,r4
0d10e6  jnb 0xfdbe.0x5,0x0d1118
0d10ea  mov r12,#0x214c
0d10ee  mov r13,#0x1f
0d10f2  calls 0x0a31a0
0d10f6  add r4,#0x8000
0d10fa  mov 0xe558,r4
0d10fe  mov r12,0xe556
0d1102  mov r13,r4
0d1104  calls 0x0a4270
0d1108  mov r8,r4
0d110a  cmp r8,#0x0
0d110c  jmpr cc_SLE,0x0d1110
0d110e  jmpr cc_UC,0x0d1112
0d1110  LAB_0d1110: mov r8,#0x0
0d1112  LAB_0d1112: mov 0xe54e,r8
0d1116  jmpr cc_UC,0x0d1120
0d1118  LAB_0d1118: mov r8,0xe556
0d111c  mov 0xe54e,r8
0d1120  LAB_0d1120: movb RL1,0x244
0d1124  movb 0xcb8c,RL1
0d1128  cmpb RL1,#0x0
0d112a  jmpr cc_EQ,0x0d113e
0d112c  cmpb RL1,#0x1
0d112e  jmpr cc_EQ,0x0d116e
0d1130  cmpb RL1,#0x2
0d1132  jmpr cc_EQ,0x0d119a
0d1134  cmpb RL1,#0x3
0d1136  jmpa cc_EQ,0x0d11bc
0d113a  jmpa cc_UC,0x0d1208
0d113e  LAB_0d113e: mov r12,0xe560
0d1142  mov r13,0xe768
0d1146  calls 0x0a4a5a
0d114a  mov 0xe550,r4
0d114e  mov r8,0xe508
0d1152  cmp r8,0xe550
0d1156  jmpr cc_SLT,0x0d117c
0d1158  mov r12,r4
0d115a  mov r13,0x9c4
0d115e  calls 0x0a4270
0d1162  cmp r4,0xe508
0d1166  jmpa cc_SGE,0x0d120a
0d116a  jmpa cc_UC,0x0d1208
0d116e  LAB_0d116e: calla cc_UC,0x0d1210
0d1172  mov r8,0xe578
0d1176  cmp r8,0xe550
0d117a  jmpr cc_SGT,0x0d1182
0d117c  LAB_0d117c: bset 0xfd6e.0xd
0d117e  jmpa cc_UC,0x0d120a
0d1182  LAB_0d1182: mov r12,0xe550
0d1186  mov r13,0x9c4
0d118a  calls 0x0a4270
0d118e  cmp r4,0xe578
0d1192  jmpa cc_SGE,0x0d120a
0d1196  jmpa cc_UC,0x0d1208
0d119a  LAB_0d119a: calla cc_UC,0x0d123e
0d119e  mov r8,0xe55c
0d11a2  cmp r8,0xe552
0d11a6  jmpr cc_SLE,0x0d11d8
0d11a8  mov r12,0xe552
0d11ac  mov r13,0x9c4
0d11b0  calls 0x0a4270
0d11b4  cmp r4,0xe55c
0d11b8  jmpr cc_SGE,0x0d1202
0d11ba  jmpr cc_UC,0x0d1200
0d11bc  LAB_0d11bc: calla cc_UC,0x0d1210
0d11c0  calla cc_UC,0x0d123e
0d11c4  mov r8,0xe578
0d11c8  cmp r8,0xe550
0d11cc  jmpr cc_SGT,0x0d11dc
0d11ce  mov r12,0xe55c
0d11d2  cmp r12,0xe552
0d11d6  jmpr cc_SGT,0x0d11dc
0d11d8  LAB_0d11d8: bset 0xfd6e.0xd
0d11da  jmpr cc_UC,0x0d1202
0d11dc  LAB_0d11dc: mov r12,0xe550
0d11e0  mov r13,0x9c4
0d11e4  calls 0x0a4270
0d11e8  cmp r4,0xe578
0d11ec  jmpr cc_SGE,0x0d1202
0d11ee  mov r12,0xe50a
0d11f2  mov r13,0x640
0d11f6  calls 0x0a42e6
0d11fa  cmp r4,0xd6de
0d11fe  jmpr cc_C,0x0d1202
0d1200  LAB_0d1200: bclr 0xfd6e.0xd
0d1202  LAB_0d1202: calla cc_UC,0x0d1274
0d1206  jmpr cc_UC,0x0d120c
0d1208  LAB_0d1208: bclr 0xfd6e.0xd
0d120a  LAB_0d120a: bclr 0xfd6e.0xe
0d120c  LAB_0d120c: mov r8,[r0+]
0d120e  rets
*/
