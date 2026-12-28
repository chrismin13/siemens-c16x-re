// thr_start_setpoint_calc @ 0ab492  (148 bytes)

/* CORRECTS fuel_acc_enrich_calc in symbols (0ab492): output 0xCFEC is the throttle angle setpoint
   used while cranking (read by 0d0776), from rpm/coolant/pedal/IAT/ambient maps; it is not
   acceleration fuelling */

void thr_start_setpoint_calc(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  if ((v_eng_flags & 2) != 0) {
    if ((v_start_gear_flags & 0x80) == 0) {
      uVar3 = lib_map2d_u16_x16y8((short)&m_air_density_iat_ect,v_rpm,v_ect);
    }
    else {
      uVar3 = lib_map2d_u16_x16y8(0x8aac,v_rpm,v_ect);
    }
    uVar1 = lib_map2d_u8_x16y16(0x8ad4,v_rpm,v_air_p_amb);
    uVar2 = lib_map1d_u8_x8(0x8acc,v_iat);
    uVar4 = lib_map1d_u16_x8(0x8ac4,v_pedal_pos);
    uVar3 = lib_add_sat_u16(uVar3,uVar4);
    uVar3 = lib_mul_u16_u8_shr7_sat(uVar3,uVar2);
    v_thr_start_air = lib_mul_u16_u8_shr7_sat(uVar3,uVar1);
    uVar5 = lib_map2d_u16_x16y16(0x8ae0,v_rpm,v_thr_start_air);
    v_thr_start_sp = uVar5 >> 2;
  }
  return;
}


/* ---- disassembly ----
0ab492  mov [-r0],r8
0ab494  jnb 0xfdbe.0x1,0x0ab522
0ab498  jnb 0xfdc4.0x7,0x0ab4b0
0ab49c  mov r12,#0x8aac
0ab4a0  mov r13,0xe15a
0ab4a4  movbz r14,0xcb55
0ab4a8  calls 0x0a3da2
0ab4ac  mov r8,r4
0ab4ae  jmpr cc_UC,0x0ab4c2
0ab4b0  LAB_0ab4b0: mov r12,#0x8ab8
0ab4b4  mov r13,0xe15a
0ab4b8  movbz r14,0xcb55
0ab4bc  calls 0x0a3da2
0ab4c0  mov r8,r4
0ab4c2  LAB_0ab4c2: mov r12,#0x8ad4
0ab4c6  mov r13,0xe15a
0ab4ca  mov r14,0xd706
0ab4ce  calls 0x0a3a34
0ab4d2  movbz r12,RL4
0ab4d4  mov [-r0],r12
0ab4d6  mov r12,#0x8acc
0ab4da  movbz r13,0xcb4f
0ab4de  calls 0x0a349a
0ab4e2  movbz r12,RL4
0ab4e4  mov [-r0],r12
0ab4e6  mov r12,#0x8ac4
0ab4ea  movbz r13,0xcb35
0ab4ee  calls 0x0a35ae
0ab4f2  mov r13,r4
0ab4f4  mov r12,r8
0ab4f6  calls 0x0a42e6
0ab4fa  mov r12,r4
0ab4fc  mov r13,[r0+]
0ab4fe  calls 0x0a4b2a
0ab502  mov r12,r4
0ab504  mov r13,[r0+]
0ab506  calls 0x0a4b2a
0ab50a  mov 0xcfee,r4
0ab50e  mov r12,#0x8ae0
0ab512  mov r13,0xe15a
0ab516  mov r14,r4
0ab518  calls 0x0a3ec4
0ab51c  shr r4,#0x2
0ab51e  mov 0xcfec,r4
0ab522  LAB_0ab522: mov r8,[r0+]
0ab524  rets
*/
