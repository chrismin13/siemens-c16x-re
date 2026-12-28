// air_mass_int_task @ 0c48ba  (98 bytes)

/* task 0x1A (100 ms Q1): integrates air mass flow 0xD6E4*0x71C/65536 into 0xD6DA (v_eng_flags.5=1)
   or 0xD6DC (v_eng_flags.5=0, > 0x7063A); resets on edge */

void air_mass_int_task(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = PSW & 1 ^ 1;
  PSW = PSW & 0xffbf | uVar1 << 6;
  if (uVar1 == 0) {
    if ((v_eng_flags & 0x20) == 0) {
      v_air_mass_int_b = 0;
    }
    else {
      v_air_mass_int_a = 0;
    }
    v_air_flags = v_air_flags & 0xffbf | ((v_eng_flags & 0x20) >> 5) << 6;
  }
  else {
    if ((v_eng_flags & 0x20) != 0) {
      uVar2 = lib_mul_u16_shr16(v_air_flow_ref,0x71c);
      v_air_mass_int_a = lib_add_sat_u16(v_air_mass_int_a,uVar2);
      return;
    }
    if (c_air_int_min < v_air_flow_ref) {
      uVar2 = lib_mul_u16_shr16(0x71c);
      v_air_mass_int_b = lib_add_sat_u16(v_air_mass_int_b,uVar2);
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0c48ba  bcmp 0xfdbe.0x5,0xfd54.0x6
0c48be  bmovn 0xff10.0x6,0xff10.0x0
0c48c2  jnb 0xff10.0x6,0x0c4908
0c48c6  jnb 0xfdbe.0x5,0x0c48e6
0c48ca  mov r12,0xd6e4
0c48ce  mov r13,#0x71c
0c48d2  calls 0x0a4b74
0c48d6  mov r13,r4
0c48d8  mov r12,0xd6da
0c48dc  calls 0x0a42e6
0c48e0  mov 0xd6da,r4
0c48e4  rets
0c48e6  LAB_0c48e6: mov r12,0xd6e4
0c48ea  cmp r12,0x63a
0c48ee  jmpr cc_ULE,0x0c491a
0c48f0  mov r13,#0x71c
0c48f4  calls 0x0a4b74
0c48f8  mov r13,r4
0c48fa  mov r12,0xd6dc
0c48fe  calls 0x0a42e6
0c4902  mov 0xd6dc,r4
0c4906  rets
0c4908  LAB_0c4908: jnb 0xfdbe.0x5,0x0c4912
0c490c  mov 0xd6da,0xff1c
0c4910  jmpr cc_UC,0x0c4916
0c4912  LAB_0c4912: mov 0xd6dc,0xff1c
0c4916  LAB_0c4916: bmov 0xfd54.0x6,0xfdbe.0x5
0c491a  LAB_0c491a: rets
*/
