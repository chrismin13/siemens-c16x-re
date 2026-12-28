// evap_idle_tq_reserve @ 0ab7c6  (78 bytes)

/* Every 10 ms (0ce79c, task 0x83): extra air held ready at idle while the tank is purged. With idle
   on, purge state 0xD01E = 4 and 704ca set, the target is curve 7db42 over the canister load minus
   0x8000, else 0; 0xD01C moves towards it by share 70132 and is one of the least reserves in
   0ab6c4. Does nothing here: 704ca = 0 and 70132 = 0, so 0xD01C stays 0 */

void evap_idle_tq_reserve(void)

{
  short sVar1;
  
  if ((((v_eng_flags & 4) == 0) || (v_evap_state != 4)) || (c_evap_idle_reserve_en == '\0')) {
    sVar1 = 0;
  }
  else {
    lib_axis_set_a_u16(0xa4a,0x1d,v_evap_can_load);
    sVar1 = lib_split1d_u16(0x1b42,0x1f);
    sVar1 = sVar1 + -0x8000;
  }
  DAT_00d01c = lib_lerp_s16(DAT_00d01c,sVar1,(ushort)c_cam_park_pt1_k._1_1_ << 8);
  return;
}


/* ---- disassembly ----
0ab7c6  jnb 0xfdbe.0x2,0x0ab7fc
0ab7ca  mov r12,0xd01e
0ab7ce  cmp r12,#0x4
0ab7d0  jmpr cc_NE,0x0ab7fc
0ab7d2  movb RL1,0x4ca
0ab7d6  jmpr cc_EQ,0x0ab7fc
0ab7d8  mov r12,#0xa4a
0ab7dc  mov r13,#0x1d
0ab7e0  mov r14,0xd02a
0ab7e4  calls 0x0a30b6
0ab7e8  mov r12,#0x1b42
0ab7ec  mov r13,#0x1f
0ab7f0  calls 0x0a31a0
0ab7f4  mov r12,r4
0ab7f6  sub r12,#0x8000
0ab7fa  jmpr cc_UC,0x0ab7fe
0ab7fc  LAB_0ab7fc: mov r12,#0x0
0ab7fe  LAB_0ab7fe: mov r13,r12
0ab800  mov r12,0xd01c
0ab804  movbz r14,0x132
0ab808  shl r14,#0x8
0ab80a  calls 0x0a4352
0ab80e  mov 0xd01c,r4
0ab812  rets
*/
