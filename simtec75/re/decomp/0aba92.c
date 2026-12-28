// evap_ctrl_transition @ 0aba92  (460 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* purge state handover (save/restore 0xD02A/26/62, timeouts 0x7070C/0E, transport delay 0xC1E3) */

void evap_ctrl_transition(void)

{
  byte extraout_RH4;
  byte extraout_RH4_00;
  
  if (DAT_00d022 == 0) {
    if (DAT_00d036 != 0) {
      if (DAT_00d036 == 2) {
        if (DAT_00d03a < c_evap_trans_s2_to) {
          v_evap_can_load = DAT_00d02e;
          v_evap_purge_ratio = DAT_00d044;
          DAT_00d062 = DAT_00d04c;
          v_evap_state = 4;
          v_evap_substate = 0;
          DAT_00d050 = v_air_flow_cyl;
          DAT_00d054 = v_air_flow_cyl;
          DAT_00d052 = v_air_flow_cyl;
          v_evap_air_flow_dly = 0;
          lib_axis_set_a_u16((short)&ax_evap_ctrl_transition_712ba,0x1c,v_air_flow_cyl);
          lib_split1d_u16(0x12d8,0x1f);
          DAT_00c1e3 = (extraout_RH4 >> 2) + c_evap_trans_dly_ofs;
        }
        else {
          v_evap_flags = v_evap_flags & 0xbffd;
          if (v_evap_state == 1) {
            v_evap_substate = 0;
          }
          else {
            v_evap_substate = 0xb;
            v_evap_state = 6;
          }
        }
        DAT_00d036 = 0;
        DAT_00d03a = 0;
        return;
      }
      if (DAT_00d036 == 1) {
        if (DAT_00d038 < _c_evap_trans_s1_to) {
          DAT_00d03e = DAT_00d040;
          v_evap_can_load = DAT_00d02e;
          DAT_00d030 = DAT_00d042;
          v_evap_purge_ratio = DAT_00d044;
          DAT_00d048 = DAT_00d046;
          DAT_00d034 = DAT_00d046;
          DAT_00d062 = DAT_00d04c;
          v_evap_state = 3;
          v_evap_substate = 0;
          DAT_00d050 = v_air_flow_cyl;
          DAT_00d054 = v_air_flow_cyl;
          DAT_00d052 = v_air_flow_cyl;
          v_evap_air_flow_dly = 0;
          lib_axis_set_a_u16((short)&ax_evap_ctrl_transition_712ba,0x1c,v_air_flow_cyl);
          lib_split1d_u16(0x12d8,0x1f);
          DAT_00c1e3 = (extraout_RH4_00 >> 2) + c_evap_trans_dly_ofs;
        }
        else if (v_evap_state == 1) {
          v_evap_substate = 0;
        }
        else {
          v_evap_substate = 0xb;
          v_evap_state = 6;
        }
        DAT_00d036 = 0;
        DAT_00d038 = 0;
        return;
      }
    }
  }
  else {
    if (DAT_00d022 == 1) {
      if (DAT_00d036 == 1) {
        DAT_00d038 = DAT_00d038 + 1;
        return;
      }
      DAT_00d040 = DAT_00d03e;
      DAT_00d042 = DAT_00d030;
      DAT_00d046 = DAT_00d048;
    }
    else {
      if (DAT_00d022 != 2) {
        return;
      }
      if (DAT_00d036 == 2) {
        DAT_00d03a = DAT_00d03a + 1;
        return;
      }
    }
    DAT_00d044 = v_evap_purge_ratio;
    DAT_00d02e = v_evap_can_load;
    DAT_00d04c = DAT_00d062;
    DAT_00d036 = DAT_00d022;
  }
  return;
}


/* ---- disassembly ----
0aba92  mov r12,0xd022
0aba96  jmpr cc_EQ,0x0abaa8
0aba98  cmp r12,#0x1
0aba9a  jmpa cc_EQ,0x0abbf2
0aba9e  cmp r12,#0x2
0abaa0  jmpa cc_EQ,0x0abc2c
0abaa4  jmpa cc_UC,0x0abc5c
0abaa8  LAB_0abaa8: mov r12,0xd036
0abaac  jmpa cc_EQ,0x0abc5c
0abab0  cmp r12,#0x2
0abab2  jmpr cc_EQ,0x0ababe
0abab4  cmp r12,#0x1
0abab6  jmpa cc_EQ,0x0abb4c
0ababa  jmpa cc_UC,0x0abc5c
0ababe  LAB_0ababe: mov r12,0xd03a
0abac2  cmp r12,0x70c
0abac6  jmpr cc_NC,0x0abb24
0abac8  mov r13,0xd02e
0abacc  mov 0xd02a,r13
0abad0  mov r14,0xd044
0abad4  mov 0xd026,r14
0abad8  mov r15,0xd04c
0abadc  mov 0xd062,r15
0abae0  mov r1,#0x4
0abae2  mov 0xd01e,r1
0abae6  mov 0xd020,0xff1c
0abaea  mov r2,0xd6e8
0abaee  mov 0xd050,r2
0abaf2  mov 0xd054,r2
0abaf6  mov 0xd052,r2
0abafa  mov 0xd032,0xff1c
0abafe  mov r12,#0x12ba
0abb02  mov r13,#0x1c
0abb06  mov r14,r2
0abb08  calls 0x0a30b6
0abb0c  mov r12,#0x12d8
0abb10  mov r13,#0x1f
0abb14  calls 0x0a31a0
0abb18  shr r4,#0xa
0abb1a  addb RL4,0x2e6
0abb1e  movb 0xc1e3,RL4
0abb22  jmpr cc_UC,0x0abb42
0abb24  LAB_0abb24: bclr 0xfd26.0x1
0abb26  bclr 0xfd26.0xe
0abb28  mov r12,0xd01e
0abb2c  cmp r12,#0x1
0abb2e  jmpr cc_NE,0x0abb36
0abb30  mov 0xd020,0xff1c
0abb34  jmpr cc_UC,0x0abb42
0abb36  LAB_0abb36: mov r12,#0xb
0abb38  mov 0xd020,r12
0abb3c  mov r13,#0x6
0abb3e  mov 0xd01e,r13
0abb42  LAB_0abb42: mov 0xd036,0xff1c
0abb46  mov 0xd03a,0xff1c
0abb4a  rets
0abb4c  LAB_0abb4c: mov r12,0xd038
0abb50  cmp r12,0x70e
0abb54  jmpr cc_NC,0x0abbce
0abb56  mov r13,0xd040
0abb5a  mov 0xd03e,r13
0abb5e  mov r14,0xd02e
0abb62  mov 0xd02a,r14
0abb66  mov r15,0xd042
0abb6a  mov 0xd030,r15
0abb6e  mov r1,0xd044
0abb72  mov 0xd026,r1
0abb76  mov r2,0xd046
0abb7a  mov 0xd048,r2
0abb7e  mov 0xd034,r2
0abb82  mov r3,0xd04c
0abb86  mov 0xd062,r3
0abb8a  mov r4,#0x3
0abb8c  mov 0xd01e,r4
0abb90  mov 0xd020,0xff1c
0abb94  mov r5,0xd6e8
0abb98  mov 0xd050,r5
0abb9c  mov 0xd054,r5
0abba0  mov 0xd052,r5
0abba4  mov 0xd032,0xff1c
0abba8  mov r12,#0x12ba
0abbac  mov r13,#0x1c
0abbb0  mov r14,r5
0abbb2  calls 0x0a30b6
0abbb6  mov r12,#0x12d8
0abbba  mov r13,#0x1f
0abbbe  calls 0x0a31a0
0abbc2  shr r4,#0xa
0abbc4  addb RL4,0x2e6
0abbc8  movb 0xc1e3,RL4
0abbcc  jmpr cc_UC,0x0abbe8
0abbce  LAB_0abbce: mov r12,0xd01e
0abbd2  cmp r12,#0x1
0abbd4  jmpr cc_NE,0x0abbdc
0abbd6  mov 0xd020,0xff1c
0abbda  jmpr cc_UC,0x0abbe8
0abbdc  LAB_0abbdc: mov r12,#0xb
0abbde  mov 0xd020,r12
0abbe2  mov r13,#0x6
0abbe4  mov 0xd01e,r13
0abbe8  LAB_0abbe8: mov 0xd036,0xff1c
0abbec  mov 0xd038,0xff1c
0abbf0  rets
0abbf2  LAB_0abbf2: mov r12,0xd022
0abbf6  cmp r12,0xd036
0abbfa  jmpr cc_NE,0x0abc02
0abbfc  sub 0xd038,0xff1e
0abc00  rets
0abc02  LAB_0abc02: mov r12,0xd03e
0abc06  mov 0xd040,r12
0abc0a  mov r13,0xd02a
0abc0e  mov 0xd02e,r13
0abc12  mov r14,0xd030
0abc16  mov 0xd042,r14
0abc1a  mov r15,0xd026
0abc1e  mov 0xd044,r15
0abc22  mov r1,0xd048
0abc26  mov 0xd046,r1
0abc2a  jmpr cc_UC,0x0abc4c
0abc2c  LAB_0abc2c: mov r12,0xd022
0abc30  cmp r12,0xd036
0abc34  jmpr cc_NE,0x0abc3c
0abc36  sub 0xd03a,0xff1e
0abc3a  rets
0abc3c  LAB_0abc3c: mov r12,0xd02a
0abc40  mov 0xd02e,r12
0abc44  mov r13,0xd026
0abc48  mov 0xd044,r13
0abc4c  LAB_0abc4c: mov r12,0xd062
0abc50  mov 0xd04c,r12
0abc54  mov r13,0xd022
0abc58  mov 0xd036,r13
0abc5c  LAB_0abc5c: rets
*/
