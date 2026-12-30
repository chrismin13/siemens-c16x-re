// obd_mil_dc_end_clr @ 0b0c08  (8 bytes)

/* Driving-cycle end (called by 0b036a): clears previous-cycle lamp latch flags 0xFD36.7..9 */

void obd_mil_dc_end_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_obd_dc_mil_flags;
  v_obd_dc_mil_flags = uVar1 & 0xff7f;
  uVar1 = v_obd_dc_mil_flags;
  v_obd_dc_mil_flags = uVar1 & 0xfeff;
  uVar1 = v_obd_dc_mil_flags;
  v_obd_dc_mil_flags = uVar1 & 0xfdff;
  return;
}


/* ---- disassembly ----
0b0c08  bclr 0xfd36.0x7
0b0c0a  bclr 0xfd36.0x8
0b0c0c  bclr 0xfd36.0x9
0b0c0e  rets
*/
