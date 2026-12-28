// tq_coordinator @ 0d13b6  (348 bytes)

/* torque coordinator (task 0x83, 10 ms): ign path 0xE578 = min(prelimit 0xE51C, max(MSR/TCU min
   0xE65A/0xE638, max(neutral floor 0xE4E8, min(rev limiter 0xE19E, 0xE500, gear limit 0xE5EA,
   0xE502, ign request 0xE590, ESP 0xE618, TCU 0xE634)))); air path 0xE576 = min(prelimit 0xE51E,
   max(MSR/TCU min 0xE65C/0xE63A, 0xE4E8, min(same static limits, ESP 0xE61A, TCU 0xE636, reserve
   request 0xCFFC))); 0xFD6E.15 = min request dominates */

void tq_coordinator(void)

{
  short sVar1;
  short sVar2;
  
  sVar1 = v_tq_revlim;
  if (v_tq_lim_unused_a <= v_tq_revlim) {
    sVar1 = v_tq_lim_unused_a;
  }
  sVar2 = v_tq_gear_limit;
  if (sVar1 < v_tq_gear_limit) {
    sVar2 = sVar1;
  }
  v_tq_req_air = v_tq_lim_unused_b;
  if (sVar2 < v_tq_lim_unused_b) {
    v_tq_req_air = sVar2;
  }
  v_tq_ign_lim_a = v_tq_req_ign_in;
  if (v_tq_req_air <= v_tq_req_ign_in) {
    v_tq_ign_lim_a = v_tq_req_air;
  }
  v_tq_ign_lim_floor = v_esp_tq_lim_fast;
  if (v_tcu_tq_max_fast <= v_esp_tq_lim_fast) {
    v_tq_ign_lim_floor = v_tcu_tq_max_fast;
  }
  if (v_tq_ign_lim_a <= v_tq_ign_lim_floor) {
    v_tq_ign_lim_floor = v_tq_ign_lim_a;
  }
  v_tq_ign_lim_b = v_tq_ign_lim_floor;
  if (v_tq_ign_lim_floor <= v_tq_floor_neutral) {
    v_tq_ign_lim_floor = v_tq_floor_neutral;
  }
  v_tq_ign_coord = v_msr_tq_min_fast;
  if (v_msr_tq_min_fast <= v_tcu_tq_min_fast) {
    v_tq_ign_coord = v_tcu_tq_min_fast;
  }
  v_tq_ign_minreq = v_tq_ign_coord;
  if (v_tq_ign_lim_floor < v_tq_ign_coord) {
    v_tq_flags2 = v_tq_flags2 | 0x8000;
  }
  else {
    v_tq_flags2 = v_tq_flags2 & 0x7fff;
    v_tq_ign_coord = v_tq_ign_lim_floor;
  }
  v_tq_req_fast = v_tq_ign_coord;
  if (v_tq_prelimit_fast <= v_tq_ign_coord) {
    v_tq_req_fast = v_tq_prelimit_fast;
  }
  sVar1 = v_esp_tq_lim_slow;
  if (v_tcu_tq_max_slow <= v_esp_tq_lim_slow) {
    sVar1 = v_tcu_tq_max_slow;
  }
  sVar2 = v_tq_air_req_reserve;
  if (sVar1 <= v_tq_air_req_reserve) {
    sVar2 = sVar1;
  }
  if (sVar2 <= v_tq_req_air) {
    v_tq_req_air = sVar2;
  }
  v_tq_air_lim = v_tq_req_air;
  sVar1 = v_msr_tq_min_slow;
  if (v_msr_tq_min_slow <= v_tcu_tq_min_slow) {
    sVar1 = v_tcu_tq_min_slow;
  }
  sVar2 = v_tq_floor_neutral;
  if (v_tq_floor_neutral <= sVar1) {
    sVar2 = sVar1;
  }
  if (v_tq_req_air <= sVar2) {
    v_tq_req_air = sVar2;
  }
  v_tq_air_coord = v_tq_req_air;
  if (v_tq_prelimit_slow <= v_tq_req_air) {
    v_tq_req_air = v_tq_prelimit_slow;
  }
  return;
}


/* ---- disassembly ----
0d13b6  mov [-r0],r8
0d13b8  sub r0,#0xa
0d13bc  mov r12,0xe19e
0d13c0  cmp r12,0xe500
0d13c4  jmpr cc_SGE,0x0d13cc
0d13c6  mov r12,0xe19e
0d13ca  jmpr cc_UC,0x0d13d0
0d13cc  LAB_0d13cc: mov r12,0xe500
0d13d0  LAB_0d13d0: mov r8,r12
0d13d2  cmp r8,0xe5ea
0d13d6  jmpr cc_SLT,0x0d13dc
0d13d8  mov r8,0xe5ea
0d13dc  LAB_0d13dc: cmp r8,0xe502
0d13e0  jmpr cc_SLT,0x0d13e6
0d13e2  mov r8,0xe502
0d13e6  LAB_0d13e6: cmp r8,0xe590
0d13ea  jmpr cc_SLE,0x0d13f2
0d13ec  mov r12,0xe590
0d13f0  jmpr cc_UC,0x0d13f4
0d13f2  LAB_0d13f2: mov r12,r8
0d13f4  LAB_0d13f4: mov 0xe57e,r12
0d13f8  mov r13,0xe618
0d13fc  cmp r13,0xe634
0d1400  jmpr cc_SGE,0x0d1408
0d1402  mov r12,0xe618
0d1406  jmpr cc_UC,0x0d140c
0d1408  LAB_0d1408: mov r12,0xe634
0d140c  LAB_0d140c: mov [r0+#0x2],r12
0d1410  cmp r12,0xe57e
0d1414  jmpr cc_SGE,0x0d141c
0d1416  mov r12,[r0+#0x2]
0d141a  jmpr cc_UC,0x0d1420
0d141c  LAB_0d141c: mov r12,0xe57e
0d1420  LAB_0d1420: mov 0xe582,r12
0d1424  cmp r12,0xe4e8
0d1428  jmpr cc_SLE,0x0d1430
0d142a  mov r12,0xe582
0d142e  jmpr cc_UC,0x0d1434
0d1430  LAB_0d1430: mov r12,0xe4e8
0d1434  LAB_0d1434: mov 0xe586,r12
0d1438  mov r13,0xe65a
0d143c  cmp r13,0xe638
0d1440  jmpr cc_SLE,0x0d1448
0d1442  mov r12,0xe65a
0d1446  jmpr cc_UC,0x0d144c
0d1448  LAB_0d1448: mov r12,0xe638
0d144c  LAB_0d144c: mov 0xe584,r12
0d1450  cmp r12,0xe586
0d1454  jmpr cc_SLE,0x0d145e
0d1456  bset 0xfd6e.0xf
0d1458  mov 0xe57c,r12
0d145c  jmpr cc_UC,0x0d1468
0d145e  LAB_0d145e: bclr 0xfd6e.0xf
0d1460  mov r12,0xe586
0d1464  mov 0xe57c,r12
0d1468  LAB_0d1468: mov r12,0xe57c
0d146c  cmp r12,0xe51c
0d1470  jmpr cc_SGE,0x0d1478
0d1472  mov r12,0xe57c
0d1476  jmpr cc_UC,0x0d147c
0d1478  LAB_0d1478: mov r12,0xe51c
0d147c  LAB_0d147c: mov 0xe578,r12
0d1480  mov r13,0xe61a
0d1484  cmp r13,0xe636
0d1488  jmpr cc_SGE,0x0d1490
0d148a  mov r12,0xe61a
0d148e  jmpr cc_UC,0x0d1494
0d1490  LAB_0d1490: mov r12,0xe636
0d1494  LAB_0d1494: mov [r0],r12
0d1496  cmp r12,0xcffc
0d149a  jmpr cc_SLE,0x0d14a2
0d149c  mov r12,0xcffc
0d14a0  jmpr cc_UC,0x0d14a4
0d14a2  LAB_0d14a2: mov r12,[r0]
0d14a4  LAB_0d14a4: mov [r0+#0x4],r12
0d14a8  cmp r12,r8
0d14aa  jmpr cc_SLE,0x0d14ae
0d14ac  jmpr cc_UC,0x0d14b2
0d14ae  LAB_0d14ae: mov r8,[r0+#0x4]
0d14b2  LAB_0d14b2: mov 0xe580,r8
0d14b6  mov r12,0xe65c
0d14ba  cmp r12,0xe63a
0d14be  jmpr cc_SLE,0x0d14c6
0d14c0  mov r8,0xe65c
0d14c4  jmpr cc_UC,0x0d14ca
0d14c6  LAB_0d14c6: mov r8,0xe63a
0d14ca  LAB_0d14ca: mov [r0+#0x6],r8
0d14ce  cmp r8,0xe4e8
0d14d2  jmpr cc_SGE,0x0d14da
0d14d4  mov r8,0xe4e8
0d14d8  jmpr cc_UC,0x0d14de
0d14da  LAB_0d14da: mov r8,[r0+#0x6]
0d14de  LAB_0d14de: mov [r0+#0x8],r8
0d14e2  cmp r8,0xe580
0d14e6  jmpr cc_SGE,0x0d14ee
0d14e8  mov r8,0xe580
0d14ec  jmpr cc_UC,0x0d14f2
0d14ee  LAB_0d14ee: mov r8,[r0+#0x8]
0d14f2  LAB_0d14f2: mov 0xe57a,r8
0d14f6  cmp r8,0xe51e
0d14fa  jmpr cc_SGE,0x0d1502
0d14fc  mov r8,0xe57a
0d1500  jmpr cc_UC,0x0d1506
0d1502  LAB_0d1502: mov r8,0xe51e
0d1506  LAB_0d1506: mov 0xe576,r8
0d150a  add r0,#0xa
0d150e  mov r8,[r0+]
0d1510  rets
*/
