// fuel_cons_init @ 0b67e4  (14 bytes)

/* Start-up of the fuel-used counter: holds it at zero for the first 300 passes (3 s, 0xD1EA) and
   marks it as not valid yet (FD46.8, FD46.9) */

void fuel_cons_init(void)

{
  DAT_00d1ea = 300;
  DAT_00fd46 = DAT_00fd46 | 0x300;
  return;
}


/* ---- disassembly ----
0b67e4  mov r12,#0x12c
0b67e8  mov 0xd1ea,r12
0b67ec  bset 0xfd46.0x8
0b67ee  bset 0xfd46.0x9
0b67f0  rets
*/
