// obd_dc_start_enter @ 0afc38  (16 bytes)

/* Called on engine start-to-run (0b038c): latches driving-cycle active bit 0xFD36.0 and calls
   0b0346 & 0b1332 */

void obd_dc_start_enter(void)

{
  ushort uVar1;
  
  uVar1 = v_obd_dc_mil_flags;
  if ((uVar1 & 1) == 0) {
    uVar1 = v_obd_dc_mil_flags;
    v_obd_dc_mil_flags = uVar1 | 1;
    obd_dc_start_slots();
    obd_dc_start_monitors();
  }
  return;
}


/* ---- disassembly ----
0afc38  jb 0xfd36.0x0,0x0afc46
0afc3c  bset 0xfd36.0x0
0afc3e  calls 0x0b0346
0afc42  calls 0x0b1332
0afc46  LAB_0afc46: rets
*/
