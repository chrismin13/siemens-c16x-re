// thr_safety_pin_boot_init @ 0ccec8  (10 bytes)

/* Boot init (0dd90c): sets 0xFD92.14, calls io_safety_pin_enable (0e6fb6), clears 0xFD5A.7 */

void thr_safety_pin_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd92;
  DAT_00fd92 = uVar1 | 0x4000;
  io_safety_pin_enable();
  uVar1 = v_mon_state_flags;
  v_mon_state_flags = uVar1 & 0xff7f;
  return;
}


/* ---- disassembly ----
0ccec8  bset 0xfd92.0xe
0cceca  calls 0x0e6fb6
0ccece  bclr 0xfd5a.0x7
0cced0  rets
*/
