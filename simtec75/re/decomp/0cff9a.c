// tq_max_calc @ 0cff9a  (102 bytes)

/* max torque: 0xE4D0 = map 0x92268(rpm/32 0xCADA, max air charge 0xE0A8); 0xE4CE = *cal 0x7080C
   (x1.10); 0xE4CC = 0xE4CE + loss 0xE648; 0xE4D4 = 0xE4D0*cal 0x7080A + 0xE648; 0xE4D2 incl.
   efficiency 0xE56E */

void tq_max_calc(void)

{
  undefined2 uVar1;
  
  v_tq_max_base = lib_map2d_u16_x8y16(0xa268,v_rpm32,v_air_max_charge);
  v_tq_max_ind = lib_mul_s16_u16_shr15_sat(v_tq_max_base,c_tq_max_fac);
  v_tq_max = lib_add_sat_s16(v_tq_max_ind,v_tq_loss_f);
  uVar1 = lib_mul_s16_u16_shr15_sat(v_tq_max_base,v_tq_eff_prod);
  v_tq_max_eff = lib_max_s16(v_tq_max_ind,uVar1);
  uVar1 = lib_mul_s16_u16_shr15_sat(v_tq_max_base,c_tq_max_b_fac);
  v_tq_max_b = lib_add_sat_s16(uVar1,v_tq_loss_f);
  return;
}


/* ---- disassembly ----
0cff9a  mov r12,#0xa268
0cff9e  movbz r13,0xcada
0cffa2  mov r14,0xe0a8
0cffa6  calls 0x0a3c84
0cffaa  mov 0xe4d0,r4
0cffae  mov r12,r4
0cffb0  mov r13,0x80c
0cffb4  calls 0x0a4a5a
0cffb8  mov 0xe4ce,r4
0cffbc  mov r12,r4
0cffbe  mov r13,0xe648
0cffc2  calls 0x0a4270
0cffc6  mov 0xe4cc,r4
0cffca  mov r12,0xe4d0
0cffce  mov r13,0xe56e
0cffd2  calls 0x0a4a5a
0cffd6  mov r13,r4
0cffd8  mov r12,0xe4ce
0cffdc  calls 0x0a4848
0cffe0  mov 0xe4d2,r4
0cffe4  mov r12,0xe4d0
0cffe8  mov r13,0x80a
0cffec  calls 0x0a4a5a
0cfff0  mov r12,r4
0cfff2  mov r13,0xe648
0cfff6  calls 0x0a4270
0cfffa  mov 0xe4d4,r4
0cfffe  rets
*/
