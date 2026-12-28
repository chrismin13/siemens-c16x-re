// fuel_inj_angle_task @ 0d5f28  (10 bytes)

/* Every 10 ms until the run-up is over (FDC2.13): works out the injection start angle. Afterwards
   fuel_inj_quantity_calc does it once per ignition event */

void fuel_inj_angle_task(void)

{
  if ((v_eng_flags2 & 0x2000) == 0) {
    fuel_inj_angle_calc();
  }
  return;
}


/* ---- disassembly ----
0d5f28  jb 0xfdc2.0xd,0x0d5f30
0d5f2c  calls 0x0d688e
0d5f30  LAB_0d5f30: rets
*/
