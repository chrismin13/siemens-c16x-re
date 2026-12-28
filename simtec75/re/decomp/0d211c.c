// tq_standstill_addon @ 0d211c  (150 bytes)

/* Setting-off air reserve, every 10 ms: 0xE596 = 0xE5B6 = (map 0x922B8(rpm, request 0xE588) -
   0x8000) x (65535 - 0xE4C4)/65536 x factor/128 x map 0x922C4(intake air, coolant temperature)/256.
   Factor on a manual car is cal 0x701AA (128 = 1.0). Only in part load (0xFDBE.3) and only while
   0xE4C4 is below 65535, that is while the car stands or has just moved off; else 0. It opens the
   throttle ahead of need, it is not itself torque at the wheels (reader 0ab6a8). Same with and
   without a gear */

void tq_standstill_addon(void)

{
  undefined1 uVar1;
  short sVar2;
  undefined2 uVar3;
  
  if (((v_eng_flags & 8) == 0) || (v_standstill_blend == -1)) {
    v_tq_standstill_addon_raw = 0;
  }
  else {
    uVar1 = c_tq_standstill_gain_ezt;
    if ((v_trans_mode != '\x01') &&
       ((uVar1 = 0, v_trans_mode != '\x03' &&
        (uVar1 = c_tq_standstill_gain_auto, v_trans_mode != '\x02')))) {
      uVar1 = c_tq_standstill_gain_man;
    }
    sVar2 = lib_map2d_u16_x8y16(0xa2b8,v_rpm32,v_tq_ind_req);
    uVar3 = lib_mul_s16_u16_shr16(sVar2 + -0x8000,-1 - v_standstill_blend);
    uVar3 = lib_mul_s16_u8_shr7_sat(uVar3,uVar1);
    uVar1 = lib_map2d_u8_x8y8(0xa2c4,v_iat,v_ect);
    v_tq_standstill_addon_raw = lib_mul_s16_u8_shr8(uVar3,uVar1);
  }
  v_tq_standstill_addon = v_tq_standstill_addon_raw;
  return;
}


/* ---- disassembly ----
0d211c  mov [-r0],r8
0d211e  mov [-r0],r6
0d2120  movb RL6,#0x0
0d2122  jnb 0xfdbe.0x3,0x0d21a0
0d2126  mov r12,0xe4c4
0d212a  cmp r12,#0xffff
0d212e  jmpr cc_NC,0x0d21a0
0d2130  movb RL1,0xcbba
0d2134  cmpb RL1,#0x1
0d2136  jmpr cc_NE,0x0d213e
0d2138  movb RL6,0x1a8
0d213c  jmpr cc_UC,0x0d2154
0d213e  LAB_0d213e: movb RL1,0xcbba
0d2142  cmpb RL1,#0x3
0d2144  jmpr cc_EQ,0x0d2154
0d2146  cmpb RL1,#0x2
0d2148  jmpr cc_NE,0x0d2150
0d214a  movb RL6,0x1ab
0d214e  jmpr cc_UC,0x0d2154
0d2150  LAB_0d2150: movb RL6,0x1aa
0d2154  LAB_0d2154: mov r12,#0xa2b8
0d2158  movbz r13,0xcada
0d215c  mov r14,0xe588
0d2160  calls 0x0a3c84
0d2164  mov r12,r4
0d2166  add r12,#0x8000
0d216a  mov r13,#0xffff
0d216e  sub r13,0xe4c4
0d2172  calls 0x0a4a42
0d2176  mov r8,r4
0d2178  mov r12,r8
0d217a  movbz r13,RL6
0d217c  calls 0x0a4996
0d2180  mov r8,r4
0d2182  mov r12,#0xa2c4
0d2186  movbz r13,0xcb4f
0d218a  movbz r14,0xcb55
0d218e  calls 0x0a36bc
0d2192  movbz r13,RL4
0d2194  mov r12,r8
0d2196  calls 0x0a4970
0d219a  mov 0xe5b6,r4
0d219e  jmpr cc_UC,0x0d21a4
0d21a0  LAB_0d21a0: mov 0xe5b6,0xff1c
0d21a4  LAB_0d21a4: mov r8,0xe5b6
0d21a8  mov 0xe596,r8
0d21ac  mov r6,[r0+]
0d21ae  mov r8,[r0+]
0d21b0  rets
*/
