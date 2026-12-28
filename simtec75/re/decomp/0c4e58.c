// air_pi_int_step @ 0c4e58  (60 bytes)

/* helper for 0c4eb4/0c5008: computes integrator step = (err * ((gain * dt_seg) >> n)) >> 16, min
   +-1 LSB when gain != 0 */

short air_pi_int_step(short param_1,short param_2,undefined1 param_3)

{
  undefined2 uVar1;
  short sVar2;
  
  if (param_1 == 0) {
    sVar2 = 0;
  }
  else {
    uVar1 = lib_mul_u16_shrn_sat_b(param_1,v_air_dt_seg,param_3);
    sVar2 = lib_mul_s16_u16_shr16(param_2,uVar1);
    if (sVar2 == 0) {
      if (param_2 < 1) {
        sVar2 = -1;
      }
      else {
        sVar2 = 1;
      }
    }
  }
  return sVar2;
}


/* ---- disassembly ----
0c4e58  mov [-r0],r9
0c4e5a  mov [-r0],r8
0c4e5c  mov r8,r12
0c4e5e  mov r9,r13
0c4e60  cmp r8,#0x0
0c4e62  jmpr cc_EQ,0x0c4e8c
0c4e64  mov [-r0],r14
0c4e66  mov r12,r8
0c4e68  mov r13,0xd716
0c4e6c  mov r14,[r0+]
0c4e6e  mov r1,r14
0c4e70  movbz r14,RL1
0c4e72  calls 0x0a4d2e
0c4e76  mov r13,r4
0c4e78  mov r12,r9
0c4e7a  calls 0x0a4a42
0c4e7e  mov r8,r4
0c4e80  jmpr cc_NE,0x0c4e8c
0c4e82  cmp r9,#0x0
0c4e84  jmpr cc_SLE,0x0c4e8a
0c4e86  mov r4,#0x1
0c4e88  jmpr cc_UC,0x0c4e8e
0c4e8a  LAB_0c4e8a: sub r8,#0x1
0c4e8c  LAB_0c4e8c: mov r4,r8
0c4e8e  LAB_0c4e8e: mov r8,[r0+]
0c4e90  mov r9,[r0+]
0c4e92  ret
*/
