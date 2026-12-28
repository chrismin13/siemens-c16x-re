// ac_torque_load @ 0d227c  (234 bytes)

/* every 10 ms (task 0x82): compressor load torque 0xE5F6 = m_ac_torque(revs, pressure) while
   0xFD2A.5, with m_ac_torque_on_fade / _off_fade after switching; the torque from CAN 0x380
   (0xD14A) instead when the compressor is on CAN */

void ac_torque_load(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  
  if ((v_ac_flags & 1) == 0) {
    v_tq_flags = v_tq_flags & 0xfeff;
  }
  else {
    v_tq_flags = v_tq_flags | 0x100;
  }
  if ((DAT_00fd74 & 0x1000) != 0) {
    if ((((DAT_00fd32 & 0x200) == 0) && ((v_flt_active_50 & 0x20) == 0)) && ((DAT_00fd34 & 2) == 0))
    {
      v_ac_torque = -DAT_00d14a;
      return;
    }
    v_ac_torque = 0;
    return;
  }
  if ((DAT_00fd2a & 0x20) == 0) {
    if ((v_tq_flags & 0x200) == 0) {
      if (DAT_00cba2 != -1) {
        DAT_00cba2 = DAT_00cba2 + '\x01';
      }
    }
    else {
      DAT_00cba2 = '\0';
      DAT_00e5f8 = v_ac_torque;
    }
    if (DAT_00cba2 == -1) {
      v_ac_torque = 0;
      sVar3 = v_ac_torque;
    }
    else {
      uVar2 = lib_map1d_u8_x8(0xa4c8,DAT_00cba2);
      sVar3 = lib_mul_s16_shr8_sat(DAT_00e5f8,(uVar2 & 0xff) << 2);
    }
  }
  else {
    if ((v_tq_flags & 0x200) == 0) {
      DAT_00cba2 = '\0';
    }
    else if (DAT_00cba2 != -1) {
      DAT_00cba2 = DAT_00cba2 + '\x01';
    }
    if ((DAT_00fda0 & 0x10) == 0) {
      sVar1 = lib_map2d_u16_x8y8(0xa4b4,v_rpm32,v_ac_pressure);
      sVar3 = sVar1 + -0x8000;
      if (DAT_00cba2 != -1) {
        uVar2 = lib_map1d_u8_x8(0xa4c0,DAT_00cba2);
        sVar3 = lib_mul_s16_shr8_sat(sVar1 + -0x8000,(uVar2 & 0xff) << 2);
      }
    }
    else {
      v_ac_torque = c_ac_tq_fault_default;
      sVar3 = v_ac_torque;
    }
  }
  v_ac_torque = sVar3;
  v_tq_flags = v_tq_flags & 0xfdff | ((DAT_00fd2a & 0x20) >> 5) << 9;
  return;
}


/* ---- disassembly ----
0d227c  jnb 0xfd9a.0x0,0x0d2284
0d2280  bset 0xfd70.0x8
0d2282  jmpr cc_UC,0x0d2286
0d2284  LAB_0d2284: bclr 0xfd70.0x8
0d2286  LAB_0d2286: jnb 0xfd74.0xc,0x0d22a8
0d228a  jb 0xfd32.0x9,0x0d22a2
0d228e  jb 0xfda8.0x5,0x0d22a2
0d2292  jb 0xfd34.0x1,0x0d22a2
0d2296  mov r12,0xd14a
0d229a  neg r12
0d229c  mov 0xe5f6,r12
0d22a0  rets
0d22a2  LAB_0d22a2: mov 0xe5f6,0xff1c
0d22a6  rets
0d22a8  LAB_0d22a8: jnb 0xfd2a.0x5,0x0d2316
0d22ac  jb 0xfd70.0x9,0x0d22b6
0d22b0  movb 0xcba2,0xff1c
0d22b4  jmpr cc_UC,0x0d22c4
0d22b6  LAB_0d22b6: movb RL1,0xcba2
0d22ba  cmpb RL1,#0xff
0d22be  jmpr cc_NC,0x0d22c4
0d22c0  subb 0xcba2,0xff1e
0d22c4  LAB_0d22c4: jnb 0xfda0.0x4,0x0d22d4
0d22c8  mov r12,0x9ba
0d22cc  mov 0xe5f6,r12
0d22d0  jmpa cc_UC,0x0d2360
0d22d4  LAB_0d22d4: mov r12,#0xa4b4
0d22d8  movbz r13,0xcada
0d22dc  movbz r14,0xc74d
0d22e0  calls 0x0a3b5c
0d22e4  add r4,#0x8000
0d22e8  mov r12,r4
0d22ea  movb RL1,0xcba2
0d22ee  cmpb RL1,#0xff
0d22f2  jmpr cc_NC,0x0d2310
0d22f4  mov [-r0],r12
0d22f6  mov r12,#0xa4c0
0d22fa  movbz r13,RL1
0d22fc  calls 0x0a349a
0d2300  movbz r13,RL4
0d2302  shl r13,#0x2
0d2304  mov r12,[r0+]
0d2306  calls 0x0a4950
0d230a  mov 0xe5f6,r4
0d230e  jmpr cc_UC,0x0d2360
0d2310  LAB_0d2310: mov 0xe5f6,r12
0d2314  jmpr cc_UC,0x0d2360
0d2316  LAB_0d2316: jnb 0xfd70.0x9,0x0d2328
0d231a  movb 0xcba2,0xff1c
0d231e  mov r12,0xe5f6
0d2322  mov 0xe5f8,r12
0d2326  jmpr cc_UC,0x0d2336
0d2328  LAB_0d2328: movb RL1,0xcba2
0d232c  cmpb RL1,#0xff
0d2330  jmpr cc_NC,0x0d2336
0d2332  subb 0xcba2,0xff1e
0d2336  LAB_0d2336: movb RL1,0xcba2
0d233a  cmpb RL1,#0xff
0d233e  jmpr cc_NC,0x0d235c
0d2340  mov r12,#0xa4c8
0d2344  movbz r13,RL1
0d2346  calls 0x0a349a
0d234a  movbz r13,RL4
0d234c  shl r13,#0x2
0d234e  mov r12,0xe5f8
0d2352  calls 0x0a4950
0d2356  mov 0xe5f6,r4
0d235a  jmpr cc_UC,0x0d2360
0d235c  LAB_0d235c: mov 0xe5f6,0xff1c
0d2360  LAB_0d2360: bmov 0xfd70.0x9,0xfd2a.0x5
0d2364  rets
*/
