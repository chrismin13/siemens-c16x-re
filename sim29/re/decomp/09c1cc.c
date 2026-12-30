// cool_byp_valve_boot_init @ 09c1cc  (12 bytes)

/* Boot init (0dd90c): clears coolant bypass valve request 0xFD12.6, 0xFD9C.7, and v_odrvA_out bit 9
   (0x200) unless overridden */

void cool_byp_valve_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = v_obd_byp_clutch_flags;
  v_obd_byp_clutch_flags = uVar1 & 0xffbf;
  uVar1 = DAT_00fd9c;
  DAT_00fd9c = uVar1 & 0xff7f;
  uVar1 = DAT_00fd9c;
  if ((uVar1 & 0x40) == 0) {
    uVar1 = v_odrvA_out;
    v_odrvA_out = uVar1 & 0xfdff;
  }
  return;
}


/* ---- disassembly ----
09c1cc  bclr 0xfd12.0x6
09c1ce  bclr 0xfd9c.0x7
09c1d0  jb 0xfd9c.0x6,0x09c1d6
09c1d4  bclr 0xfdc4.0x9
09c1d6  LAB_09c1d6: rets
*/
