// fuel_base_quantity @ 0aac5e  (100 bytes)

/* 0xCC74 = base petrol quantity per injection (5.333 us units) = air charge 0xD6DE x cal 0x707BA x
   map 0x73419; called only from fuel_transient_comp, once per segment */

void fuel_base_quantity(void)

{
  short sVar1;
  undefined2 uVar2;
  
  if (!(bool)((byte)((v_eng_flags & 2) >> 1) | (byte)v_eng_flags & 1)) {
    lib_axis_set_a_u16((short)&DAT_071178,0x1c,v_rpm);
    lib_axis_set_b_u16(0x119a,0x1c,v_air_charge_pred);
    sVar1 = lib_split2d_u8((short)&m_fuel_base_ve_data,0x1c);
    uVar2 = lib_mul_u16_shr15_sat(v_air_charge_pred,c_fuel_base_k);
    uVar2 = lib_mul_u16_shr15_sat(uVar2,sVar1 << 8);
    v_fuel_base = lib_mul_u16_shrn_sat(uVar2,0x7f33,0xd);
    return;
  }
  v_fuel_base = 0;
  return;
}


/* ---- disassembly ----
0aac5e  bcmp 0xfdbe.0x1,0xfdbe.0x0
0aac62  jmpr cc_NV,0x0aac6a
0aac64  mov 0xcc74,0xff1c
0aac68  rets
0aac6a  LAB_0aac6a: mov r12,#0x1178
0aac6e  mov r13,#0x1c
0aac72  mov r14,0xe15a
0aac76  calls 0x0a30b6
0aac7a  mov r12,#0x119a
0aac7e  mov r13,#0x1c
0aac82  mov r14,0xd6de
0aac86  calls 0x0a310a
0aac8a  mov r12,#0x3419
0aac8e  mov r13,#0x1c
0aac92  calls 0x0a31d8
0aac96  movbz r12,RL4
0aac98  shl r12,#0x8
0aac9a  mov [-r0],r12
0aac9c  mov r12,0xd6de
0aaca0  mov r13,0x7ba
0aaca4  calls 0x0a4b7c
0aaca8  mov r12,r4
0aacaa  mov r13,[r0+]
0aacac  calls 0x0a4b7c
0aacb0  mov r12,r4
0aacb2  mov r13,#0x7f33
0aacb6  mov r14,#0xd
0aacb8  calls 0x0a4b52
0aacbc  mov 0xcc74,r4
0aacc0  rets
*/
