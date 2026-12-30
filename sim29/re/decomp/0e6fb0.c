// io_safety_pin_boot_init @ 0e6fb0  (6 bytes)

/* Boot init for ETC H-bridge / safety cutoff pin P3.15: drives P3.15 high (enabled), clears cutoff
   flag 0xFD94.0 */

void io_safety_pin_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = P3;
  P3 = uVar1 | 0x8000;
  uVar1 = DAT_00fd94;
  DAT_00fd94 = uVar1 & 0xfffe;
  return;
}


/* ---- disassembly ----
0e6fb0  bset 0xffc4.0xf
0e6fb2  bclr 0xfd94.0x0
0e6fb4  rets
*/
