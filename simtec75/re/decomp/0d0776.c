// thr_setpoint_start_ramp @ 0d0776  (158 bytes)

/* Throttle target while and after cranking, every 10 ms (cal 0x704C2 = 1): cranking (0xFDBE.1) =
   0xCFEC from 0ab492; when cranking ends 0xFD6A.13 starts a ramp, and 0xE4BA moves to the normal
   target 0xD75A by at most map 0x921C0 (rpm, coolant) per pass until it is within one step (0d07cc
   to 0d080c); after that 0xE4BA = 0xD75A */

void thr_setpoint_start_ramp(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  if (c_thr_start_ramp_en == '\0') {
    v_thr_setpoint_start = v_air_thr_angle_sp;
  }
  else {
    if ((v_eng_flags & 2) == 0) {
      if ((v_tps_start_flags & 0x4000) != 0) {
        v_tps_start_flags = v_tps_start_flags | 0x2000;
      }
      if ((v_tps_start_flags & 0x2000) == 0) {
        v_thr_setpoint_start = v_air_thr_angle_sp;
      }
      else {
        uVar1 = lib_map2d_u16_x16y8(0xa1c0,v_rpm,v_ect);
        uVar2 = lib_absdiff_u16(v_thr_setpoint_start,v_air_thr_angle_sp);
        if (uVar1 < uVar2) {
          if (v_air_thr_angle_sp < v_thr_setpoint_start) {
            v_thr_setpoint_start = lib_sub_sat_u16(uVar1);
          }
          else {
            uVar3 = lib_add_sat_u16(v_thr_setpoint_start,uVar1);
            v_thr_setpoint_start = lib_clamp_u16(uVar3,0,0x3fff);
          }
        }
        else {
          v_thr_setpoint_start = v_air_thr_angle_sp;
          v_tps_start_flags = v_tps_start_flags & 0xdfff;
        }
      }
    }
    else {
      v_thr_setpoint_start = v_thr_start_sp;
    }
    v_tps_start_flags = v_tps_start_flags & 0xbfff | ((v_eng_flags & 2) >> 1) << 0xe;
  }
  return;
}


/* ---- disassembly ----
0d0776  mov [-r0],r8
0d0778  movb RL1,0x4c2
0d077c  jmpa cc_EQ,0x0d0808
0d0780  jnb 0xfdbe.0x1,0x0d0790
0d0784  mov r12,0xcfec
0d0788  mov 0xe4ba,r12
0d078c  jmpa cc_UC,0x0d0802
0d0790  LAB_0d0790: jnb 0xfd6a.0xe,0x0d0796
0d0794  bset 0xfd6a.0xd
0d0796  LAB_0d0796: jnb 0xfd6a.0xd,0x0d07fa
0d079a  mov r12,#0xa1c0
0d079e  mov r13,0xe15a
0d07a2  movbz r14,0xcb55
0d07a6  calls 0x0a3da2
0d07aa  mov r8,r4
0d07ac  mov r12,0xe4ba
0d07b0  mov r13,0xd75a
0d07b4  calls 0x0a4ea8
0d07b8  cmp r4,r8
0d07ba  jmpr cc_ULE,0x0d07ee
0d07bc  mov r12,0xe4ba
0d07c0  cmp r12,0xd75a
0d07c4  jmpr cc_ULE,0x0d07d2
0d07c6  mov r13,r8
0d07c8  calls 0x0a4eb2
0d07cc  mov 0xe4ba,r4
0d07d0  jmpr cc_UC,0x0d0802
0d07d2  LAB_0d07d2: mov r12,0xe4ba
0d07d6  mov r13,r8
0d07d8  calls 0x0a42e6
0d07dc  mov r12,r4
0d07de  mov r13,#0x0
0d07e0  mov r14,#0x3fff
0d07e4  calls 0x0a478a
0d07e8  mov 0xe4ba,r4
0d07ec  jmpr cc_UC,0x0d0802
0d07ee  LAB_0d07ee: mov r8,0xd75a
0d07f2  mov 0xe4ba,r8
0d07f6  bclr 0xfd6a.0xd
0d07f8  jmpr cc_UC,0x0d0802
0d07fa  LAB_0d07fa: mov r8,0xd75a
0d07fe  mov 0xe4ba,r8
0d0802  LAB_0d0802: bmov 0xfd6a.0xe,0xfdbe.0x1
0d0806  jmpr cc_UC,0x0d0810
0d0808  LAB_0d0808: mov r8,0xd75a
0d080c  mov 0xe4ba,r8
0d0810  LAB_0d0810: mov r8,[r0+]
0d0812  rets
*/
