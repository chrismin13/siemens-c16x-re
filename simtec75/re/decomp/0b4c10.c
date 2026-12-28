// cru_speed_filter @ 0b4c10  (70 bytes)

/* 10 ms Tustin (bilinear) low-pass of 0xE694 (v_speed_x128) -> 0xD1AC (v_veh_speed_f, km/h*128);
   state 0xD1B2 = prev input */

void cru_speed_filter(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  uVar1 = lib_mul_u16_shr16(v_veh_speed_f,v_cru_speed_filt_a);
  uVar2 = lib_mul_u16_shr16(v_cru_speed_raw_prev,v_cru_speed_filt_b);
  uVar1 = lib_add_sat_u16(uVar2,uVar1);
  uVar2 = lib_mul_u16_shr16(v_speed_x128,v_cru_speed_filt_b);
  v_veh_speed_f = lib_add_sat_u16(uVar2,uVar1);
  v_cru_speed_raw_prev = v_speed_x128;
  return;
}


/* ---- disassembly ----
0b4c10  mov r12,0xd1ac
0b4c14  mov r13,0xd1b0
0b4c18  calls 0x0a4b74
0b4c1c  mov [-r0],r4
0b4c1e  mov r12,0xd1b2
0b4c22  mov r13,0xd1ae
0b4c26  calls 0x0a4b74
0b4c2a  mov r12,r4
0b4c2c  mov r13,[r0+]
0b4c2e  calls 0x0a42e6
0b4c32  mov [-r0],r4
0b4c34  mov r12,0xe694
0b4c38  mov r13,0xd1ae
0b4c3c  calls 0x0a4b74
0b4c40  mov r12,r4
0b4c42  mov r13,[r0+]
0b4c44  calls 0x0a42e6
0b4c48  mov 0xd1ac,r4
0b4c4c  mov r12,0xe694
0b4c50  mov 0xd1b2,r12
0b4c54  rets
*/
