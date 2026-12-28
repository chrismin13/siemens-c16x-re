// tq_min_air_calc @ 0d123e  (54 bytes)

/* 0xE552 = max(0xE54E, 0xE4D8) + cal 0x709C2 (11 Nm); 0xE554 = same max + cal 0x709C8 (9 Nm) */

void tq_min_air_calc(void)

{
  short sVar1;
  
  sVar1 = v_tq_min_ind;
  if (v_tq_min_ind <= v_tq_min_comb) {
    sVar1 = v_tq_min_comb;
  }
  v_tq_min_air = lib_add_sat_s16(sVar1,c_tq_min_offset);
  v_tq_near_min_level = lib_add_sat_s16(sVar1,c_tq_min_offset_b);
  return;
}


/* ---- disassembly ----
0d123e  mov [-r0],r8
0d1240  mov r12,0xe54e
0d1244  cmp r12,0xe4d8
0d1248  jmpr cc_SLE,0x0d1250
0d124a  mov r12,0xe54e
0d124e  jmpr cc_UC,0x0d1254
0d1250  LAB_0d1250: mov r12,0xe4d8
0d1254  LAB_0d1254: mov r8,r12
0d1256  mov r13,0x9c2
0d125a  calls 0x0a4270
0d125e  mov 0xe552,r4
0d1262  mov r12,r8
0d1264  mov r13,0x9c8
0d1268  calls 0x0a4270
0d126c  mov 0xe554,r4
0d1270  mov r8,[r0+]
0d1272  ret
*/
