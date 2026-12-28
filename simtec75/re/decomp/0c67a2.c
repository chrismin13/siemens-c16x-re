// sens_map_grad_filter @ 0c67a2  (104 bytes)

/* filtered MAP ADC step size D77A for diagnostics only; the air model uses the unfiltered average
    */

void sens_map_grad_filter(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  if ((v_pwr_flags & 0x800) != 0) {
    DAT_00d778 = lib_absdiff_u16(v_map_adc,v_map_adc_prev);
    if (DAT_00d778 < c_map_grad_deadband) {
      DAT_00d778 = 0;
    }
    uVar1 = lib_mul_u16_u8_shr7_sat(DAT_00d778,c_map_grad_in_gain);
    uVar2 = lib_mul_u16_u8_shr8(v_map_adc_grad_f,c_map_grad_decay);
    v_map_adc_grad_f = lib_add_sat_u16(uVar2,uVar1);
    if (0x3ff < v_map_adc_grad_f) {
      v_map_adc_grad_f = 0x3ff;
    }
    v_map_adc_prev = v_map_adc;
  }
  return;
}


/* ---- disassembly ----
0c67a2  mov [-r0],r8
0c67a4  jnb 0xfd8a.0xb,0x0c6806
0c67a8  mov r12,0xe0dc
0c67ac  mov r13,0xd776
0c67b0  calls 0x0a4ea8
0c67b4  mov r8,r4
0c67b6  cmp r8,0x816
0c67ba  jmpr cc_NC,0x0c67c2
0c67bc  mov 0xd778,0xff1c
0c67c0  jmpr cc_UC,0x0c67c6
0c67c2  LAB_0c67c2: mov 0xd778,r8
0c67c6  LAB_0c67c6: mov r12,0xd778
0c67ca  movbz r13,0x204
0c67ce  calls 0x0a4b2a
0c67d2  mov [-r0],r4
0c67d4  mov r12,0xd77a
0c67d8  movbz r13,0x205
0c67dc  calls 0x0a4b1a
0c67e0  mov r12,r4
0c67e2  mov r13,[r0+]
0c67e4  calls 0x0a42e6
0c67e8  mov r8,r4
0c67ea  cmp r8,#0x3ff
0c67ee  jmpr cc_ULE,0x0c67fa
0c67f0  mov r8,#0x3ff
0c67f4  mov 0xd77a,r8
0c67f8  jmpr cc_UC,0x0c67fe
0c67fa  LAB_0c67fa: mov 0xd77a,r8
0c67fe  LAB_0c67fe: mov r8,0xe0dc
0c6802  mov 0xd776,r8
0c6806  LAB_0c6806: mov r8,[r0+]
0c6808  rets
*/
