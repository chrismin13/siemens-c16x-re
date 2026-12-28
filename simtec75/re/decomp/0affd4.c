// sys_addrsel2_init @ 0affd4  (6 bytes)

/* CCP: sets the address window ADDRSEL2 to 0x406 after calibration access was unlocked (0a8ca8 at
   0a9402) */

void sys_addrsel2_init(void)

{
  ADDRSEL2 = 0x406;
  return;
}


/* ---- disassembly ----
0affd4  mov 0xfe1a,#0x406
0affd8  rets
*/
