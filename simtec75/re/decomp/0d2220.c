// tq_demand_cruise_maxsel @ 0d2220  (92 bytes)

/* 20 ms (alt passes of task 0x81): 0xE5EC = max(0xD18E, 0xE4BE) while FD3C.14 else 0xE4BE (sets
   FD70.6 cruise>=pedal, FD70.7 cruise>pedal); 0xE5EE = min(0xE5EC, 0x8000); drops cruise
   immediately when FD3C.14 clears on cancel or suspend */

void tq_demand_cruise_maxsel(void)

{
  if ((v_cru_flags & 0x4000) == 0) {
    v_demand_maxsel = v_pedal_demand;
    v_tq_flags = v_tq_flags & 0xff7f;
  }
  else {
    v_demand_maxsel = v_cru_demand;
    if (v_cru_demand <= v_pedal_demand) {
      v_demand_maxsel = v_pedal_demand;
    }
    if (v_pedal_demand <= v_cru_demand) {
      if (v_pedal_demand < v_cru_demand) {
        v_tq_flags = v_tq_flags | 0xc0;
      }
      else {
        v_tq_flags = v_tq_flags & 0xff7f | 0x40;
      }
      goto LAB_0d2262;
    }
  }
  v_tq_flags = v_tq_flags & 0xffbf;
LAB_0d2262:
  if (v_demand_maxsel < 0x8000) {
    v_demand_final = v_demand_maxsel;
    return;
  }
  v_demand_final = 0x8000;
  return;
}


/* ---- disassembly ----
0d2220  jnb 0xfd3c.0xe,0x0d2256
0d2224  mov r12,0xd18e
0d2228  cmp r12,0xe4be
0d222c  jmpr cc_ULE,0x0d2234
0d222e  mov r12,0xd18e
0d2232  jmpr cc_UC,0x0d2238
0d2234  LAB_0d2234: mov r12,0xe4be
0d2238  LAB_0d2238: mov 0xe5ec,r12
0d223c  mov r13,0xd18e
0d2240  cmp r13,0xe4be
0d2244  jmpr cc_C,0x0d2260
0d2246  bset 0xfd70.0x6
0d2248  cmp r13,0xe4be
0d224c  jmpr cc_ULE,0x0d2252
0d224e  bset 0xfd70.0x7
0d2250  jmpr cc_UC,0x0d2262
0d2252  LAB_0d2252: bclr 0xfd70.0x7
0d2254  jmpr cc_UC,0x0d2262
0d2256  LAB_0d2256: mov r12,0xe4be
0d225a  mov 0xe5ec,r12
0d225e  bclr 0xfd70.0x7
0d2260  LAB_0d2260: bclr 0xfd70.0x6
0d2262  LAB_0d2262: mov r12,0xe5ec
0d2266  cmp r12,#0x8000
0d226a  jmpr cc_NC,0x0d2272
0d226c  mov 0xe5ee,r12
0d2270  rets
0d2272  LAB_0d2272: mov r12,#0x8000
0d2276  mov 0xe5ee,r12
0d227a  rets
*/
