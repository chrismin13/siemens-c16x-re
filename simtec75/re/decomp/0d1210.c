// tq_min_ign_calc @ 0d1210  (46 bytes)

/* Lowest torque the spark path may aim for: 0xE550 = max(least torque 0xE54E x spark factor 0xE768,
   burn limit 0xE4D8) + cal 0x709C2 (352 = 11 Nm) (0d1238). Called from 0d108a in mode 1 (0d116e)
   and mode 3 (0d11bc); stock 0x70244 = 3 */

void tq_min_ign_calc(void)

{
  short sVar1;
  
  sVar1 = lib_mul_s16_u16_shr15_sat(v_tq_min_ind,v_ign_eff_retlim);
  if (sVar1 <= v_tq_min_comb) {
    sVar1 = v_tq_min_comb;
  }
  v_tq_min_ign = lib_add_sat_s16(sVar1,c_tq_min_offset);
  return;
}


/* ---- disassembly ----
0d1210  mov r12,0xe54e
0d1214  mov r13,0xe768
0d1218  calls 0x0a4a5a
0d121c  mov r12,r4
0d121e  mov [-r0],r12
0d1220  cmp r12,0xe4d8
0d1224  jmpr cc_SLE,0x0d122a
0d1226  mov r12,[r0]
0d1228  jmpr cc_UC,0x0d122e
0d122a  LAB_0d122a: mov r12,0xe4d8
0d122e  LAB_0d122e: add r0,#0x2
0d1230  mov r13,0x9c2
0d1234  calls 0x0a4270
0d1238  mov 0xe550,r4
0d123c  ret
*/
