// obd_dc_start_slots @ 0b0346  (36 bytes)

/* Called by 0afc38 on driving-cycle start: updates all active slots via 0b01e0, clears trip bits
   (0b16f6), resets simcond (0b182c) & stub 0b15ac */

void obd_dc_start_slots(void)

{
  byte bVar1;
  byte bVar2;
  
  for (bVar2 = 0; bVar1 = v_obd_dtc_slot_cnt, bVar2 < bVar1; bVar2 = bVar2 + 1) {
    obd_slot_mil_inc_eval(bVar2);
  }
  obd_dtc_trip_clr_all();
  obd_simcond_reset_all();
  obd_hook_stub_0b15ac();
  return;
}


/* ---- disassembly ----
0b0346  mov [-r0],r6
0b0348  movb RL6,#0x0
0b034a  jmpr cc_UC,0x0b0354
0b034c  LAB_0b034c: movbz r12,RL6
0b034e  calls 0x0b01e0
0b0352  addb RL6,#0x1
0b0354  LAB_0b0354: cmpb RL6,0xc3d0
0b0358  jmpr cc_C,0x0b034c
0b035a  calls 0x0b16f6
0b035e  calls 0x0b182c
0b0362  calls 0x0b15ac
0b0366  mov r6,[r0+]
0b0368  rets
*/
