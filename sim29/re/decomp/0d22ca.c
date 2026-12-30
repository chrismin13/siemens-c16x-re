// cru_10ms_phase_dispatch @ 0d22ca  (56 bytes)

/* 10 ms (task 0x12 0d2860) 4-phase cruise scheduler (0xF3F9: 0->0d2124, 1->0d162e, 2->0d1bf6,
   3->idle; effective 40 ms period) */

void cru_10ms_phase_dispatch(void)

{
  char cVar1;
  
  cVar1 = DAT_00f3f9 + '\x01';
  if (DAT_00f3f9 == '\0') {
    DAT_00f3f9 = cVar1;
    cru_switch_decode();
    return;
  }
  if (DAT_00f3f9 == '\x01') {
    DAT_00f3f9 = cVar1;
    cru_target_speed_mgr();
    return;
  }
  if (DAT_00f3f9 == '\x02') {
    DAT_00f3f9 = cVar1;
    cru_state_machine();
    return;
  }
  if (DAT_00f3f9 == '\x03') {
    DAT_00f3f9 = 0;
    return;
  }
  DAT_00f3f9 = 0;
  return;
}


/* ---- disassembly ----
0d22ca  movb RL4,0xf3f9
0d22ce  subb 0xf3f9,0xff1e
0d22d2  cmpb RL4,#0x0
0d22d4  jmpr cc_EQ,0x0d22e4
0d22d6  cmpb RL4,#0x1
0d22d8  jmpr cc_EQ,0x0d22ea
0d22da  cmpb RL4,#0x2
0d22dc  jmpr cc_EQ,0x0d22f0
0d22de  cmpb RL4,#0x3
0d22e0  jmpr cc_EQ,0x0d22f6
0d22e2  jmpr cc_UC,0x0d22fc
0d22e4  LAB_0d22e4: calls 0x0d2124
0d22e8  rets
0d22ea  LAB_0d22ea: calls 0x0d162e
0d22ee  rets
0d22f0  LAB_0d22f0: calls 0x0d1bf6
0d22f4  rets
0d22f6  LAB_0d22f6: movb 0xf3f9,0xff1c
0d22fa  rets
0d22fc  LAB_0d22fc: movb 0xf3f9,0xff1c
0d2300  rets
*/
