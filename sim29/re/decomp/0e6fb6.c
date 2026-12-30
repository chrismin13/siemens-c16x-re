// io_safety_pin_enable @ 0e6fb6  (6 bytes)

/* Enables ETC H-bridge / safety cutoff pin P3.15 (high) and clears cutoff flag 0xFD94.0; called
   from 0ccec8/0cced2/0ccee4 */

void io_safety_pin_enable(void)

{
  ushort uVar1;
  
  uVar1 = P3;
  P3 = uVar1 | 0x8000;
  uVar1 = DAT_00fd94;
  DAT_00fd94 = uVar1 & 0xfffe;
  return;
}


/* ---- disassembly ----
0e6fb6  bset 0xffc4.0xf
0e6fb8  bclr 0xfd94.0x0
0e6fba  rets
*/
