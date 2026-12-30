// io_safety_pin_disable @ 0e6fbc  (6 bytes)

/* Disables ETC H-bridge / safety cutoff pin P3.15 (low) and sets cutoff flag 0xFD94.0 on
   safety/limp reaction (called from 0ccee4) */

void io_safety_pin_disable(void)

{
  ushort uVar1;
  
  uVar1 = P3;
  P3 = uVar1 & 0x7fff;
  uVar1 = DAT_00fd94;
  DAT_00fd94 = uVar1 | 1;
  return;
}


/* ---- disassembly ----
0e6fbc  bclr 0xffc4.0xf
0e6fbe  bset 0xfd94.0x0
0e6fc0  rets
*/
