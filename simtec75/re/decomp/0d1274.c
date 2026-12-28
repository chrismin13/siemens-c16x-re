// tq_near_min_flag @ 0d1274  (36 bytes)

/* Says that the engine is near its lowest torque: sets 0xFD6E.14 when the best torque from the
   present air 0xE55C is at or below 0xE554, clears it when 0xE55C is above 0xE554 + cal 0x709C6 (64
   = 2 Nm). Called from 0d108a in modes 2 and 3 (0d1202). While set, the spark path takes the
   request without its extra filter (0d1ede) */

void tq_near_min_flag(void)

{
  short sVar1;
  
  if (v_tq_act_base <= v_tq_near_min_level) {
    v_tq_flags2 = v_tq_flags2 | 0x4000;
    return;
  }
  sVar1 = lib_add_sat_s16(v_tq_near_min_level,c_near_min_hyst);
  if (sVar1 < v_tq_act_base) {
    v_tq_flags2 = v_tq_flags2 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
0d1274  mov r12,0xe55c
0d1278  cmp r12,0xe554
0d127c  jmpr cc_SGT,0x0d1282
0d127e  bset 0xfd6e.0xe
0d1280  ret
0d1282  LAB_0d1282: mov r12,0xe554
0d1286  mov r13,0x9c6
0d128a  calls 0x0a4270
0d128e  cmp r4,0xe55c
0d1292  jmpr cc_SGE,0x0d1296
0d1294  bclr 0xfd6e.0xe
0d1296  LAB_0d1296: ret
*/
